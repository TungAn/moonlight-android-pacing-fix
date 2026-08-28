#!/bin/sh
set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
REPO_ROOT=$(CDPATH= cd -- "$SCRIPT_DIR/../../../../.." && pwd)
TMP_DIR=$(mktemp -d)
trap 'rm -rf "$TMP_DIR"' EXIT HUP INT TERM

find_shader_tools() {
    if [ -n "${ANDROID_NDK_HOME:-}" ]; then
        ndk_root=$ANDROID_NDK_HOME
    elif [ -n "${ANDROID_NDK_ROOT:-}" ]; then
        ndk_root=$ANDROID_NDK_ROOT
    else
        sdk_root=${ANDROID_SDK_ROOT:-${ANDROID_HOME:-}}
        if [ -z "$sdk_root" ] && [ -f "$REPO_ROOT/local.properties" ]; then
            sdk_root=$(sed -n 's/^sdk.dir=//p' "$REPO_ROOT/local.properties" | head -n 1)
        fi
        ndk_version=$(sed -n 's/.*ndkVersion[[:space:]]*"\([^"]*\)".*/\1/p' \
            "$REPO_ROOT/app/build.gradle" | head -n 1)
        if [ -z "$sdk_root" ] || [ -z "$ndk_version" ]; then
            return 1
        fi
        ndk_root=$sdk_root/ndk/$ndk_version
    fi

    case "$(uname -s)" in
        Darwin) host_tag=darwin-x86_64 ;;
        Linux) host_tag=linux-x86_64 ;;
        *) return 1 ;;
    esac

    SHADER_TOOL_DIR=$ndk_root/shader-tools/$host_tag
    [ -x "$SHADER_TOOL_DIR/glslc" ] && [ -x "$SHADER_TOOL_DIR/spirv-val" ]
}

if [ -n "${GLSLC:-}" ]; then
    GLSLC_BIN=$GLSLC
elif command -v glslc >/dev/null 2>&1; then
    GLSLC_BIN=$(command -v glslc)
elif find_shader_tools; then
    GLSLC_BIN=$SHADER_TOOL_DIR/glslc
else
    echo "Unable to find glslc. Set GLSLC or ANDROID_NDK_HOME." >&2
    exit 1
fi

if [ -n "${SPIRV_VAL:-}" ]; then
    SPIRV_VAL_BIN=$SPIRV_VAL
elif command -v spirv-val >/dev/null 2>&1; then
    SPIRV_VAL_BIN=$(command -v spirv-val)
else
    if [ -z "${SHADER_TOOL_DIR:-}" ]; then
        find_shader_tools || true
    fi
    if [ -n "${SHADER_TOOL_DIR:-}" ] && [ -x "$SHADER_TOOL_DIR/spirv-val" ]; then
        SPIRV_VAL_BIN=$SHADER_TOOL_DIR/spirv-val
    else
        echo "Unable to find spirv-val. Set SPIRV_VAL or ANDROID_NDK_HOME." >&2
        exit 1
    fi
fi

"$GLSLC_BIN" -O -fshader-stage=vert "$SCRIPT_DIR/screen.vert" \
    -o "$TMP_DIR/screen.vert.spv"
"$GLSLC_BIN" -O -fshader-stage=frag "$SCRIPT_DIR/screen.frag" \
    -o "$TMP_DIR/screen.frag.spv"
"$SPIRV_VAL_BIN" "$TMP_DIR/screen.vert.spv"
"$SPIRV_VAL_BIN" "$TMP_DIR/screen.frag.spv"

emit_array() {
    array_name=$1
    binary_path=$2
    printf 'static const uint32_t %s[] = {\n' "$array_name"
    od -An -v -t x4 "$binary_path" | awk '{
        for (i = 1; i <= NF; i++) {
            printf "    0x%s,\n", $i
        }
    }'
    printf '};\n'
}

{
    printf '%s\n' '// AUTO-GENERATED - do not edit. Run generate_vulkan_shaders.sh.'
    printf '%s\n\n' '#pragma once'
    emit_array vertCode "$TMP_DIR/screen.vert.spv"
    printf '\n'
    emit_array fragCode "$TMP_DIR/screen.frag.spv"
} > "$TMP_DIR/vulkan_shaders.h"

cp "$TMP_DIR/screen.vert.spv" "$SCRIPT_DIR/screen.vert.spv"
cp "$TMP_DIR/screen.frag.spv" "$SCRIPT_DIR/screen.frag.spv"
cp "$TMP_DIR/vulkan_shaders.h" "$SCRIPT_DIR/vulkan_shaders.h"

wc -c "$SCRIPT_DIR/screen.vert.spv" "$SCRIPT_DIR/screen.frag.spv"
