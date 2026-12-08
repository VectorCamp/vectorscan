# Whole-variant COFF symbol renamer for clang-cl fat-runtime builds (invoked by
# cmake/build_wrapper.cmake). Unlike upstream build_wrapper.sh, clang-cl has no
# libc.so symbol list to exclude, so we collect all external defined symbols
# across a variant's objects and apply one `sym -> <prefix>_sym` map to every
# object. Definitions and sibling references are renamed; undefined CRT and
# shared hs_exec_common references are never in the map and stay intact.

param(
    [Parameter(Mandatory)][string]$prefix,
    [Parameter(Mandatory)][string]$keepfile,
    [Parameter(Mandatory)][string]$objdir,
    [string]$nm = 'llvm-nm',
    [string]$objcopy = 'llvm-objcopy'
)

$ErrorActionPreference = 'Stop'

$objs = @(Get-ChildItem -LiteralPath $objdir -Recurse -Filter *.obj -File)
if (-not $objs) { exit 0 }

# Combine already-renamed prefix + keep-list literals/regexes into one case-sensitive regex.
$skip = (@("^$([regex]::Escape($prefix))_") + @(
    Get-Content -LiteralPath $keepfile | ForEach-Object { $_.Trim() } |
        Where-Object { $_ -and $_[0] -ne '#' } |
        ForEach-Object { if ($_ -match '[\^$*\[\].]') { "(?:$_)" } else { "^$([regex]::Escape($_))$" } }
)) -join '|'

# shortcut: passes all .obj paths on one command line (~45 files, well under 32 KB); switch to @rsp if object count grows
$nmOut = & $nm -g --defined-only --quiet $objs.FullName
if ($LASTEXITCODE -ne 0) { throw "$nm failed (exit $LASTEXITCODE)" }

# Uppercase T/D/B/R = external defined sections (-cmatch excludes locals t/d/b/r).
$owned = @(
    $nmOut |
        ForEach-Object { if ($_ -cmatch '^\s*[0-9a-fA-F]+\s+[TDBR]\s+(\S+)\s*$') { $Matches[1] } } |
        Where-Object { $_ -cnotmatch $skip } |
        Sort-Object -Unique -CaseSensitive
)
if (-not $owned) { exit 0 }

$mapfile = Join-Path $objdir "fat_rename_$prefix.syms"
# ASCII (no BOM): llvm-objcopy --redefine-syms cannot parse a UTF-16/BOM file,
# which is what Set-Content writes by default on Windows PowerShell.
$owned | ForEach-Object { "$_ ${prefix}_$_" } | Set-Content -LiteralPath $mapfile -Encoding ascii
try {
    foreach ($obj in $objs) {
        & $objcopy "--redefine-syms=$mapfile" $obj.FullName
        if ($LASTEXITCODE -ne 0) { throw "$objcopy failed on $($obj.FullName) (exit $LASTEXITCODE)" }
    }
} finally {
    Remove-Item -LiteralPath $mapfile -ErrorAction SilentlyContinue
}
