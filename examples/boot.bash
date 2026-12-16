#!/usr/bin/bash
# SPDX-License-Identifier: AGPL-3.0-or-later

set -eu
cd "$(dirname "${BASH_SOURCE[0]}")/.."

# read Linux/x86 boot header through xloadflags
# https://docs.kernel.org/arch/x86/boot.html
read-boot-header() {
  local -n bytes="${1}"
  local path="${2}"
  local -ri size=0x238
  local dump

  [[ -f "${path}" && -r "${path}" ]] || return 1

  # put all bytes on one line so read -a preserves their offsets
  dump="$(od -An -tu1 -N "${size}" -w"${size}" < "${path}")" || return 2
  read -ra bytes <<< "${dump}" || return 3
  (( ${#bytes[@]} == size )) || return 4
}

decode-little-endian() {
  local -n value="${1}"
  local -i byte bits=0
  shift

  value=0
  for byte in "${@}"; do
    value=$(( value | byte << bits ))
    (( bits += 8 ))
  done
}

check-kernel() {
  local path="${1}"
  local -ri XLF_KERNEL_64=1
  local -a header
  local -i boot_flag signature protocol xloadflags

  read-boot-header header "${path}" || {
    local status="${?}"
    >&2 printf 'Cannot read kernel boot header: %s\n' "${path}"
    return "${status}"
  }

  decode-little-endian boot_flag  "${header[@]:0x1fe:2}"
  decode-little-endian signature  "${header[@]:0x202:4}"
  decode-little-endian protocol   "${header[@]:0x206:2}"
  decode-little-endian xloadflags "${header[@]:0x236:2}"

  if (( boot_flag != 0xaa55 || signature != 0x53726448 )); then  # HdrS
    >&2 printf 'Unknown x86 Linux kernel image: %s\n' "${path}"
    return 5
  elif (( protocol < 0x020c )); then
    >&2 printf 'Incompatible Linux boot protocol, version >= 2.12 required: %s\n' "${path}"
    return 6
  elif (( !(xloadflags & XLF_KERNEL_64) )); then
    >&2 printf 'Not an x86_64 Linux kernel image: %s\n' "${path}"
    return 7
  fi
}

target="${TARGET:-$(uname -m)}"
readonly target

if [[ "${target}" != x86_64 ]]; then
  >&2 printf 'Unsupported boot target: %s\n' "${target}"
  exit 1
fi

CONFIGURATION="${CONFIGURATION:-${target}}"
declare -rx CONFIGURATION

readonly build="build/${CONFIGURATION}"
readonly kernel="${KERNEL:-/boot/vmlinuz-linux}"
readonly console="${CONSOLE:-null}"

check-kernel "${kernel}"

make -s lone tools
work="$(mktemp -d "${TMPDIR:-${build}}/lone-boot.XXXXXXXX")"
trap 'rm -r -- "${work}"' EXIT

readonly root="${work}/root"
readonly image="${work}/root.img"

mkdir -p "${root}"/{dev,proc,sys}
cp "${build}/lone" "${root}/lone"

{
  printf '%s\n' '{ path [] program follows }'
  cat examples/init.ln
} > "${work}/segment"
"${build}/tools/lone-embed" "${root}/lone" "${work}/segment"

truncate -s 32M "${image}"
mke2fs -q -t ext4 -d "${root}" -F "${image}"

declare -a arguments=(
  root=/dev/vda
  rootfstype=ext4
  ro
  init=lone
  "console=${console}"
  "${@}"
)

declare -a qemu_options=(
  -accel tcg
  -cpu max
  -smp 1
  -m 384M
  -nodefaults
  -nic none
  -display none
  -serial mon:stdio
  -no-reboot
  -kernel "${kernel}"
  # QEMU expects literal commas to be doubled
  -drive "file=${image//,/,,},if=virtio,format=raw,readonly=on"
  -append "${arguments[*]}"
)

qemu-system-x86_64 "${qemu_options[@]}"
