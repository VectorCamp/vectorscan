#!/bin/sh -e
set -e

NM="${NM:-nm}"

CC=$1
LIBC=$2
LIBCSYMS=$3
EXTRA_NM_FLAG=${4:-}

cleanup () {
    rm -f "${RAW_SYMS}" "${TMP_SYMS}"
}
RAW_SYMS=$(mktemp -p /tmp libcsyms.raw.XXXXX)
TMP_SYMS=$(mktemp -p /tmp libcsyms.out.XXXXX)
trap cleanup INT QUIT EXIT

# Find location of C Library
LIBC_SO=$(${CC} --print-file-name="${LIBC}")

NM_FLAG="-f"
# Run nm directly so a missing library or nm failure aborts immediately
${NM} ${NM_FLAG} posix ${EXTRA_NM_FLAG} -g "${LIBC_SO}" > "${RAW_SYMS}"

# get all unique symbol names from libc as plain literals (no -D flag for static libs)
tr -d '\r' < "${RAW_SYMS}" | sed 's/\([^ @]*\).*/\1/' | grep -v '^$' | LC_ALL=C sort -u > "${TMP_SYMS}"

if [ ! -s "${TMP_SYMS}" ]; then
    echo "$0: no symbols extracted from ${LIBC_SO}" >&2
    exit 1
fi

mv -f "${TMP_SYMS}" "${LIBCSYMS}"

