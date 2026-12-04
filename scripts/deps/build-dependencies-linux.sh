#!/usr/bin/env bash

set -e

# Options:
#   --libretro        static, position-independent libraries for the libretro core, without Qt.
#   --qt <version>    build this Qt version instead of the tested one (6.7.2 or newer).
#   --sdl3 <version>  build this SDL3 version instead of the tested one (3.2.0 or newer).
#   --system-qt       don't build Qt; install the distribution's Qt 6.7 or newer.
#   --system-sdl3     don't build SDL3; install the distribution's SDL3 3.2 or newer.
LIBRETRO=0
BUILD_QT=1
BUILD_SDL3=1
QT_TESTED=6.12.1
SDL3_TESTED=3.4.20
QT=$QT_TESTED
SDL3=$SDL3_TESTED
QT_MINIMUM=6.7.2
SDL3_MINIMUM=3.2.0

usage() {
	echo "Syntax: $0 [--libretro] [--qt <version> | --system-qt] [--sdl3 <version> | --system-sdl3] <output directory>"
	exit 1
}

while [ "$#" -gt 1 ]; do
	case "$1" in
		--libretro) LIBRETRO=1 ;;
		--system-qt) BUILD_QT=0 ;;
		--system-sdl3) BUILD_SDL3=0 ;;
		--qt) QT="$2"; shift ;;
		--sdl3) SDL3="$2"; shift ;;
		*) usage ;;
	esac
	shift
done

if [ "$#" -ne 1 ] || [ "${1:0:1}" == "-" ]; then
	usage
fi

version_at_least() {
	[ "$(printf '%s\n%s\n' "$2" "$1" | sort -V | head -n1)" == "$2" ]
}

if ! version_at_least "$QT" "$QT_MINIMUM"; then
	echo "Qt $QT is older than the minimum, $QT_MINIMUM."
	exit 1
fi
if ! version_at_least "$SDL3" "$SDL3_MINIMUM"; then
	echo "SDL3 $SDL3 is older than the minimum, $SDL3_MINIMUM."
	exit 1
fi
if [ "$LIBRETRO" == 1 ]; then
	BUILD_QT=0
fi

SCRIPTDIR=$(realpath $(dirname "${BASH_SOURCE[0]}"))
NPROCS="$(getconf _NPROCESSORS_ONLN)"
INSTALLDIR="$1"
if [ "${INSTALLDIR:0:1}" != "/" ]; then
	INSTALLDIR="$PWD/$INSTALLDIR"
fi

LIBBACKTRACE=ad106d5fdd5d960bd33fae1c48a351af567fd075
LIBJPEG=9f
LIBPNG=1.6.59
LIBWEBP=1.6.0
ZSTD=1.6.0

CPUINFO=7524ad504fdcfcf75a18a133da6abd75c5d48053
DISCORD_RPC=144f3a3f1209994d8d9e8a87964a989cb9911c1e
SHADERC=4984f691acbbb22d5b11b786330c4b6e6c4a9820
SOUNDTOUCH=463ade388f3a51da078dc9ed062bf28e4ba29da7
SPIRV_CROSS=vulkan-sdk-1.4.363.0

if [ "$LIBRETRO" == 1 ]; then
	SHARED=OFF
	STATIC=ON
	export CFLAGS="${CFLAGS} -fPIC"
	export CXXFLAGS="${CXXFLAGS} -fPIC"
	CMAKE_COMMON=(-DCMAKE_POSITION_INDEPENDENT_CODE=ON -DBUILD_SHARED_LIBS=OFF)
	CMAKE_SHADERC=("${CMAKE_COMMON[@]}" -DSHADERC_SKIP_INSTALL=ON)
	AUTOTOOLS_LIBRARY_TYPE=(--enable-static --disable-shared --with-pic)
else
	SHARED=ON
	STATIC=OFF
	CMAKE_COMMON=(-DBUILD_SHARED_LIBS=ON)
	CMAKE_SHADERC=()
	AUTOTOOLS_LIBRARY_TYPE=(--disable-static --enable-shared)
fi

mkdir -p deps-build
cd deps-build

cat > SHASUMS <<EOF
fd6f417fe9e3a071cf1424a5152d926a34c4a3c5070745470be6cf12a404ed79  $LIBBACKTRACE.zip
04705c110cb2469caa79fb71fba3d7bf834914706e9641a4589485c1f832565b  jpegsrc.v$LIBJPEG.tar.gz
d80dd2a38a37f803cb9b6ac7b14bd6e74ddc3b654780a8380bdf93523fdb4389  libpng-$LIBPNG.tar.xz
e4ab7009bf0629fd11982d4c2aa83964cf244cffba7347ecd39019a9e38c4564  libwebp-$LIBWEBP.tar.gz
2ba599ae2a257976278e7e71e998433a387bfd18aa7b78678229fd5d84f5e9b8  zstd-$ZSTD.tar.gz
e1351218d270db49c3dddcba04fb2153b09731ea3fa6830e423f5952f44585be  cpuinfo-$CPUINFO.tar.gz
3eea5ccce6670c126282f1ba4d32c19d486db49a1a5cbfb8d6f48774784d310c  discord-rpc-$DISCORD_RPC.tar.gz
8aaa129107d711894a92b75b1ec54b39fba9b6ae54453fa1dbdd76e6d4d92e2f  shaderc-$SHADERC.tar.gz
fe45c2af99f6102d2704277d392c1c83b55180a70bfd17fb888cc84a54b70573  soundtouch-$SOUNDTOUCH.tar.gz
EOF

DOWNLOADS=()
UNCHECKED=()
if [ "$BUILD_SDL3" == 1 ]; then
	DOWNLOADS+=(-O "https://github.com/libsdl-org/SDL/releases/download/release-$SDL3/SDL3-$SDL3.tar.gz")
	if [ "$SDL3" == "$SDL3_TESTED" ]; then
		echo "f3bb06f55bed9557227a700af2ea62e49497ebdf58037732a731a5fb3ef8581f  SDL3-$SDL3_TESTED.tar.gz" >> SHASUMS
	else
		UNCHECKED+=("SDL3-$SDL3.tar.gz")
	fi
fi
if [ "$BUILD_QT" == 1 ]; then
	for module in qtbase qtimageformats qtsvg qttools qttranslations qtwayland; do
		DOWNLOADS+=(-O "https://download.qt.io/archive/qt/${QT%.*}/$QT/submodules/$module-everywhere-src-$QT.tar.xz")
		if [ "$QT" != "$QT_TESTED" ]; then
			UNCHECKED+=("$module-everywhere-src-$QT.tar.xz")
		fi
	done
	if [ "$QT" == "$QT_TESTED" ]; then
		cat >> SHASUMS <<EOF
cd837bb9fd631e20439a04eaa0c2f252f19ad92fdf5adf10229d0fbc2fab2d53  qtbase-everywhere-src-$QT_TESTED.tar.xz
20a40732228cf0734c5b2335d4a816c1cab97dcdcc6d13073c0b1065e1c6c608  qtimageformats-everywhere-src-$QT_TESTED.tar.xz
6a7157a9a0556a129ae6582c7fbe57a0d6c0b83083cfcbd38d5d4a93b30c46e1  qtsvg-everywhere-src-$QT_TESTED.tar.xz
0d3d1a7eba32d1477f36211fb527c2c75f60cb10f3ddc41fdb804fd94147b640  qttools-everywhere-src-$QT_TESTED.tar.xz
5d537a0b849df9a0586fb20435ce232bc3e21e95025134f6ea8f5cc19622158a  qttranslations-everywhere-src-$QT_TESTED.tar.xz
226cafcfd3b8c009f178d157d0772f902f6ee693ee39d219aba50eef0473c143  qtwayland-everywhere-src-$QT_TESTED.tar.xz
EOF
	fi
fi

curl -C - -L --retry 5 --retry-all-errors --retry-delay 5 \
	-O "https://github.com/ianlancetaylor/libbacktrace/archive/$LIBBACKTRACE.zip" \
	-O "https://ijg.org/files/jpegsrc.v$LIBJPEG.tar.gz" \
	-O "https://downloads.sourceforge.net/project/libpng/libpng16/$LIBPNG/libpng-$LIBPNG.tar.xz" \
	-O "https://storage.googleapis.com/downloads.webmproject.org/releases/webp/libwebp-$LIBWEBP.tar.gz" \
	-O "https://github.com/facebook/zstd/releases/download/v$ZSTD/zstd-$ZSTD.tar.gz" \
	-o "cpuinfo-$CPUINFO.tar.gz" "https://github.com/stenzek/cpuinfo/archive/$CPUINFO.tar.gz" \
	-o "discord-rpc-$DISCORD_RPC.tar.gz" "https://github.com/stenzek/discord-rpc/archive/$DISCORD_RPC.tar.gz" \
	-o "shaderc-$SHADERC.tar.gz" "https://github.com/stenzek/shaderc/archive/$SHADERC.tar.gz" \
	-o "soundtouch-$SOUNDTOUCH.tar.gz" "https://github.com/stenzek/soundtouch/archive/$SOUNDTOUCH.tar.gz" \
	"${DOWNLOADS[@]}"

shasum -a 256 --check SHASUMS
if [ "${#UNCHECKED[@]}" -gt 0 ]; then
	echo "Not checked against a known checksum; compare with the project's published sums:"
	shasum -a 256 "${UNCHECKED[@]}"
fi

# Have to clone with git, because it does version detection.
if [ ! -d "SPIRV-Cross" ]; then
  git clone https://github.com/KhronosGroup/SPIRV-Cross/ -b $SPIRV_CROSS --depth 1
fi

echo "Building libbacktrace..."
rm -fr "libbacktrace-$LIBBACKTRACE"
unzip "$LIBBACKTRACE.zip"
cd "libbacktrace-$LIBBACKTRACE"
./configure --prefix="$INSTALLDIR" "${AUTOTOOLS_LIBRARY_TYPE[@]}"
make
make install
cd ..

echo "Building libpng..."
rm -fr "libpng-$LIBPNG"
tar xf "libpng-$LIBPNG.tar.xz"
cd "libpng-$LIBPNG"
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" "${CMAKE_COMMON[@]}" -DPNG_TESTS=OFF -DPNG_STATIC=$STATIC -DPNG_SHARED=$SHARED -DPNG_TOOLS=OFF -B build -G Ninja
cmake --build build --parallel
ninja -C build install
cd ..

echo "Building libjpeg..."
rm -fr "jpeg-$LIBJPEG"
tar xf "jpegsrc.v$LIBJPEG.tar.gz"
cd "jpeg-$LIBJPEG"
mkdir build
cd build
../configure --prefix="$INSTALLDIR" "${AUTOTOOLS_LIBRARY_TYPE[@]}"
make "-j$NPROCS"
make install
cd ../..

echo "Building Zstandard..."
rm -fr "zstd-$ZSTD"
tar xf "zstd-$ZSTD.tar.gz"
cd "zstd-$ZSTD"
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" "${CMAKE_COMMON[@]}" -DZSTD_BUILD_SHARED=$SHARED -DZSTD_BUILD_STATIC=$STATIC -DZSTD_BUILD_PROGRAMS=OFF -B build -G Ninja build/cmake
cmake --build build --parallel
ninja -C build install
cd ..

echo "Building WebP..."
rm -fr "libwebp-$LIBWEBP"
tar xf "libwebp-$LIBWEBP.tar.gz"
cd "libwebp-$LIBWEBP"
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" -B build -G Ninja \
  -DWEBP_BUILD_ANIM_UTILS=OFF -DWEBP_BUILD_CWEBP=OFF -DWEBP_BUILD_DWEBP=OFF -DWEBP_BUILD_GIF2WEBP=OFF -DWEBP_BUILD_IMG2WEBP=OFF \
  -DWEBP_BUILD_VWEBP=OFF -DWEBP_BUILD_WEBPINFO=OFF -DWEBP_BUILD_WEBPMUX=OFF -DWEBP_BUILD_EXTRAS=OFF "${CMAKE_COMMON[@]}"
cmake --build build --parallel
ninja -C build install
cd ..

if [ "$BUILD_SDL3" == 1 ]; then
echo "Building SDL3..."
rm -fr "SDL3-$SDL3"
tar xf "SDL3-$SDL3.tar.gz"
cd "SDL3-$SDL3"
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" "${CMAKE_COMMON[@]}" -DSDL_SHARED=$SHARED -DSDL_STATIC=$STATIC -DSDL_STATIC_PIC=ON -DSDL_X11_XSCRNSAVER=OFF -G Ninja
cmake --build build --parallel
ninja -C build install
cd ..
fi

if [ "$BUILD_QT" == 1 ]; then
# Couple notes:
# -fontconfig is needed otherwise Qt Widgets render only boxes.
# -qt-doubleconversion avoids a dependency on libdouble-conversion.
# ICU avoids pulling in a bunch of large libraries, and hopefully we can get away without it.
# OpenGL is needed to render window decorations in Wayland, apparently.
echo "Building Qt Base..."
rm -fr "qtbase-everywhere-src-$QT"
tar xf "qtbase-everywhere-src-$QT.tar.xz"
cd "qtbase-everywhere-src-$QT"
patch -p1 < "$SCRIPTDIR/qtbase-disable-pcre2-jit.patch"
mkdir build
cd build
../configure -prefix "$INSTALLDIR" -release -dbus-linked -gui -widgets -fontconfig -qt-doubleconversion -ssl -openssl-runtime -opengl desktop -qpa xcb -xkbcommon -xcb -gtk -- -DFEATURE_cups=OFF -DFEATURE_dbus=ON -DFEATURE_icu=OFF -DFEATURE_sql=OFF -DFEATURE_system_png=ON -DFEATURE_system_jpeg=ON -DFEATURE_system_zlib=ON -DFEATURE_system_freetype=ON -DFEATURE_system_harfbuzz=ON
cmake --build . --parallel
ninja install
cd ../../

echo "Building Qt SVG..."
rm -fr "qtsvg-everywhere-src-$QT"
tar xf "qtsvg-everywhere-src-$QT.tar.xz"
cd "qtsvg-everywhere-src-$QT"
mkdir build
cd build
"$INSTALLDIR/bin/qt-configure-module" .. -- -DCMAKE_PREFIX_PATH="$INSTALLDIR"
cmake --build . --parallel
ninja install
cd ../../

echo "Building Qt Image Formats..."
rm -fr "qtimageformats-everywhere-src-$QT"
tar xf "qtimageformats-everywhere-src-$QT.tar.xz"
cd "qtimageformats-everywhere-src-$QT"
mkdir build
cd build
"$INSTALLDIR/bin/qt-configure-module" .. -- -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DFEATURE_system_webp=ON
cmake --build . --parallel
ninja install
cd ../../

echo "Building Qt Wayland..."
rm -fr "qtwayland-everywhere-src-$QT"
tar xf "qtwayland-everywhere-src-$QT.tar.xz"
cd "qtwayland-everywhere-src-$QT"
mkdir build
cd build
"$INSTALLDIR/bin/qt-configure-module" .. -- -DCMAKE_PREFIX_PATH="$INSTALLDIR"
cmake --build . --parallel
ninja install
cd ../../

echo "Installing Qt Tools..."
rm -fr "qttools-everywhere-src-$QT"
tar xf "qttools-everywhere-src-$QT.tar.xz"
cd "qttools-everywhere-src-$QT"

mkdir build
cd build
"$INSTALLDIR/bin/qt-configure-module" .. -- -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_DISABLE_FIND_PACKAGE_WrapLibClang=ON -DFEATURE_assistant=OFF -DFEATURE_clang=OFF -DFEATURE_designer=ON -DFEATURE_kmap2qmap=OFF -DFEATURE_pixeltool=OFF -DFEATURE_pkg_config=OFF -DFEATURE_qev=OFF -DFEATURE_qtattributionsscanner=OFF -DFEATURE_qtdiag=OFF -DFEATURE_qtplugininfo=OFF
cmake --build . --parallel
ninja install
cd ../../

echo "Installing Qt Translations..."
rm -fr "qttranslations-everywhere-src-$QT"
tar xf "qttranslations-everywhere-src-$QT.tar.xz"
cd "qttranslations-everywhere-src-$QT"
mkdir build
cd build
"$INSTALLDIR/bin/qt-configure-module" .. -- -DCMAKE_PREFIX_PATH="$INSTALLDIR"
cmake --build . --parallel
ninja install
cd ../../

fi

echo "Building shaderc..."
rm -fr "shaderc-$SHADERC"
tar xf "shaderc-$SHADERC.tar.gz"
cd "shaderc-$SHADERC"
if [ "$LIBRETRO" == 1 ]; then
	sed -i 's/add_library(shaderc_shared SHARED/add_library(shaderc_shared STATIC/' libshaderc/CMakeLists.txt
fi
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" "${CMAKE_SHADERC[@]}" -DSHADERC_SKIP_TESTS=ON -DSHADERC_SKIP_EXAMPLES=ON -DSHADERC_SKIP_COPYRIGHT_CHECK=ON -B build -G Ninja
cmake --build build --parallel
if [ "$LIBRETRO" == 1 ]; then
	install -Dm644 -t "$INSTALLDIR/include/shaderc" libshaderc/include/shaderc/*.h libshaderc/include/shaderc/*.hpp
	{
		echo "CREATE $INSTALLDIR/lib/libshaderc_combined.a"
		find build -name '*.a' -printf 'ADDLIB %p\n'
		echo "SAVE"
		echo "END"
	} | ar -M
else
	ninja -C build install
fi
cd ..

echo "Building SPIRV-Cross..."
cd SPIRV-Cross
rm -fr build
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" "${CMAKE_COMMON[@]}" -DSPIRV_CROSS_SHARED=$SHARED -DSPIRV_CROSS_STATIC=$STATIC -DSPIRV_CROSS_CLI=OFF -DSPIRV_CROSS_ENABLE_TESTS=OFF -DSPIRV_CROSS_ENABLE_GLSL=ON -DSPIRV_CROSS_ENABLE_HLSL=OFF -DSPIRV_CROSS_ENABLE_MSL=OFF -DSPIRV_CROSS_ENABLE_CPP=OFF -DSPIRV_CROSS_ENABLE_REFLECT=OFF -DSPIRV_CROSS_ENABLE_C_API=ON -DSPIRV_CROSS_ENABLE_UTIL=ON -B build -G Ninja
cmake --build build --parallel
ninja -C build install
cd ..

echo "Building cpuinfo..."
rm -fr "cpuinfo-$CPUINFO"
tar xf "cpuinfo-$CPUINFO.tar.gz"
cd "cpuinfo-$CPUINFO"
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" "${CMAKE_COMMON[@]}" -DCPUINFO_LIBRARY_TYPE=$( [ "$LIBRETRO" == 1 ] && echo static || echo shared ) -DCPUINFO_RUNTIME_TYPE=$( [ "$LIBRETRO" == 1 ] && echo static || echo shared ) -DCPUINFO_LOG_LEVEL=error -DCPUINFO_LOG_TO_STDIO=ON -DCPUINFO_BUILD_TOOLS=OFF -DCPUINFO_BUILD_UNIT_TESTS=OFF -DCPUINFO_BUILD_MOCK_TESTS=OFF -DCPUINFO_BUILD_BENCHMARKS=OFF -DUSE_SYSTEM_LIBS=ON -B build -G Ninja
cmake --build build --parallel
ninja -C build install
cd ..

echo "Building discord-rpc..."
rm -fr "discord-rpc-$DISCORD_RPC"
tar xf "discord-rpc-$DISCORD_RPC.tar.gz"
cd "discord-rpc-$DISCORD_RPC"
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" "${CMAKE_COMMON[@]}" -B build -G Ninja
cmake --build build --parallel
ninja -C build install
cd ..

echo "Building soundtouch..."
rm -fr "soundtouch-$SOUNDTOUCH"
tar xf "soundtouch-$SOUNDTOUCH.tar.gz"
cd "soundtouch-$SOUNDTOUCH"
SOUNDTOUCH_IPO=ON
if [ "$LIBRETRO" == 1 ]; then
	sed -i -e 's/add_library(SoundTouchDLL SHARED/add_library(SoundTouchDLL STATIC/' \
		-e 's/install(TARGETS SoundTouchDLL EXPORT SoundTouchTargets)/install(TARGETS SoundTouch SoundTouchDLL EXPORT SoundTouchTargets)/' CMakeLists.txt
	SOUNDTOUCH_IPO=OFF
fi
cmake "${CMAKE_COMMON[@]}" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$INSTALLDIR" -DCMAKE_INSTALL_PREFIX="$INSTALLDIR" -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=$SOUNDTOUCH_IPO -B build -G Ninja
cmake --build build --parallel
ninja -C build install
cd ..

echo "Cleaning up..."
cd ..
rm -fr deps-build
