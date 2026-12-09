#!/bin/sh -e

NM="${NM:-nm}"

CC=$1
LIBC=$2
LIBCSYMS=$3
EXTRA_NM_FLAG=${4:-}

# Find location of C Library
LIBC_SO=$(${CC} --print-file-name=${LIBC})

NM_FLAG="-f"
# get all unique symbol names from libc as plain literals (no -D flag for static libs)
${NM} ${NM_FLAG} posix ${EXTRA_NM_FLAG} -g ${LIBC_SO} | tr -d '\r' | sed 's/\([^ @]*\).*/\1/' | grep -v '^$' | LC_ALL=C sort -u > ${LIBCSYMS}

