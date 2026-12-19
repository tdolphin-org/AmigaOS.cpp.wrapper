#!/bin/sh
#
# install-aros-cross.sh -- install an AROS/Zune cross toolchain under a
# conventional architecture-specific path.
#
# AROS does not ship with a fixed install location: each user builds it wherever
# the AROS "rebuild.sh" archive is unpacked. This script maps a build tree to
# /opt/aros (x86) or /opt/aros64 (x86_64), using symlinks and compiler wrappers
# that bake in the matching sysroot.
#
# Requires root to write into /opt (use sudo).
# Usage:
#   sudo install-aros-cross.sh --arch x86 --toolchain /home/you/aros-toolchain-i386 \
#       --sysroot /home/you/aros-linux-i386/bin/linux-i386/AROS/Development \
#       /home/you/Aros/arosbuilds
#   sudo install-aros-cross.sh --arch x86_64 /home/you/Aros/arosbuilds
#   sudo install-aros-cross.sh --arch x86_64 --dry-run /home/you/Aros/arosbuilds
#
# Exit codes: 0 = success, 1 = missing/bad args, 2 = source tree not found.

set -eu

RUN=1
ARCH=x86_64
ARGBUILD=""
TC_OVERRIDE=""
DEV_OVERRIDE=""
while [ "$#" -gt 0 ]; do
    case "$1" in
        --dry-run) RUN=0 ;;
        --arch)
            [ "$#" -ge 2 ] || {
                echo "error: --arch requires x86 or x86_64" >&2
                exit 1
            }
            ARCH="$2"
            shift
            ;;
        --toolchain)
            [ "$#" -ge 2 ] || {
                echo "error: --toolchain requires a directory path" >&2
                exit 1
            }
            TC_OVERRIDE="$2"
            shift
            ;;
        --sysroot)
            [ "$#" -ge 2 ] || {
                echo "error: --sysroot requires a directory path" >&2
                exit 1
            }
            DEV_OVERRIDE="$2"
            shift
            ;;
        -h|--help) sed -n '2,40p' "$0"; exit 0 ;;
        --*)
            echo "error: unknown option '$1'" >&2
            exit 1
            ;;
        *)
            [ -z "$ARGBUILD" ] || {
                echo "error: pass only one AROS build tree" >&2
                exit 1
            }
            ARGBUILD="$1"
            ;;
    esac
    shift
done

case "$ARCH" in
    x86)
        PREFIX=i386-aros
        DEST=/opt/aros
        SYSROOT_VARIABLE=AROS_SYSROOT
        ;;
    x86_64)
        PREFIX=x86_64-aros
        DEST=/opt/aros64
        SYSROOT_VARIABLE=AROS_64_SYSROOT
        ;;
    *)
        echo "error: unsupported architecture '$ARCH' (use x86 or x86_64)" >&2
        exit 1
        ;;
esac

if [ -z "$ARGBUILD" ]; then
    echo "error: pass the path to your AROS build tree (use --arch x86 or x86_64)" >&2
    exit 1
fi
if ! ARGBUILD="$(cd "$ARGBUILD" 2>/dev/null && pwd)"; then
    echo "error: AROS build tree is not a directory" >&2
    exit 2
fi

# ---- locate the selected architecture's toolchain and Development sysroot ---
TC=""
DEV=""
if [ -n "$TC_OVERRIDE" ]; then
    if ! TC="$(cd "$TC_OVERRIDE" 2>/dev/null && pwd)"; then
        echo "error: toolchain directory '$TC_OVERRIDE' is not accessible" >&2
        exit 2
    fi
else
    for d in "$ARGBUILD"/toolchain-*; do
        [ -d "$d" ] && [ -x "$d/$PREFIX-gcc" ] && TC="$d"
    done
    if [ -z "$TC" ]; then
        for d in "$ARGBUILD"/core-*-*/bin/*-*/*; do
            [ -x "$d/$PREFIX-gcc" ] && TC="$d"
        done
    fi
fi

if [ -n "$DEV_OVERRIDE" ]; then
    if ! DEV="$(cd "$DEV_OVERRIDE" 2>/dev/null && pwd)"; then
        echo "error: sysroot directory '$DEV_OVERRIDE' is not accessible" >&2
        exit 2
    fi
else
    for d in "$ARGBUILD"/core-*/bin/*-*/AROS/Development \
        "$ARGBUILD"/aros-linux-i386*/bin/*/AROS/Development; do
        [ -d "$d" ] || continue
        core_name=${d#"$ARGBUILD"/}
        core_name=${core_name%%/*}
        case "$ARCH:$core_name" in
            x86_64:*x86_64*) DEV="$d" ;;
            x86:*x86_64*) ;;
            x86:*i386*|x86:*i486*|x86:*i586*|x86:*i686*|x86:*x86*) DEV="$d" ;;
        esac
    done
fi

if [ -z "$TC" ]; then
    echo "error: could not locate the $ARCH AROS cross toolchain under '$ARGBUILD'" >&2
    exit 2
fi
if [ -z "$DEV" ]; then
    echo "error: could not locate the $ARCH AROS Development (sysroot) dir under '$ARGBUILD'" >&2
    exit 2
fi
if [ ! -x "$TC/$PREFIX-g++" ] || [ ! -x "$TC/$PREFIX-ar" ]; then
    echo "error: '$TC' is missing the required $PREFIX-g++ or $PREFIX-ar tool" >&2
    exit 2
fi
echo "found toolchain: $TC"
echo "found Development: $DEV"
echo

BIN="$DEST/bin"
if [ "$RUN" = "0" ]; then
    echo "[dry-run] would install to $DEST"
fi

step() {
    echo "[install] $1"
    [ "$RUN" = "1" ] || echo "  (skipped - dry-run)"
}

mk() {
    step "mkdir -p $1"
    [ "$RUN" = "1" ] || return 0
    mkdir -p "$1"
}

lnk() { # src dst
    step "ln -s '$1' '$2'"
    [ "$RUN" = "1" ] || return 0
    ln -sfn "$1" "$2"
}

# ---- 1. symlink the toolchain + sysroot -------------------------------------
mk "$DEST"
lnk "$TC" "$DEST/toolchain"
lnk "$DEV" "$DEST/Development"

# ---- 2. create compiler wrappers with a baked --sysroot ----------------------
# Binutils do not accept --sysroot, so their wrappers pass arguments unchanged.
mk "$BIN"
for t in gcc g++; do
    src="$TC/$PREFIX-$t"
    [ -x "$src" ] || continue
    wr="$BIN/$PREFIX-$t"
    if [ "$RUN" = "0" ]; then
        step "write wrapper $wr -> $PREFIX-$t"
        continue
    fi
    {
        echo "#!/bin/sh"
        echo "exec \"$DEST/toolchain/$PREFIX-$t\" --sysroot=\"$DEST/Development\" \"\$@\""
    } > "$wr"
    chmod +x "$wr"
    echo "[install] wrote $wr"
done
for t in ar nm ranlib strip objdump; do
    src="$TC/$PREFIX-$t"
    [ -x "$src" ] || continue
    wr="$BIN/$PREFIX-$t"
    if [ "$RUN" = "0" ]; then
        step "write wrapper $wr -> $PREFIX-$t"
        continue
    fi
    {
        echo "#!/bin/sh"
        echo "exec \"$DEST/toolchain/$PREFIX-$t\" \"\$@\""
    } > "$wr"
    chmod +x "$wr"
    echo "[install] wrote $wr"
done

echo
cat <<EOF
Done.

Add this to your shell profile (e.g. ~/.bashrc):

    export PATH=$BIN:\$PATH
    export $SYSROOT_VARIABLE=$DEST/Development

Then build:

    make cross_aros_$ARCH

The compiler wrappers bake in --sysroot, so '$PREFIX-g++' does not need
an explicit --sysroot argument.
EOF
