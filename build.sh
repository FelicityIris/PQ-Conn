#!/bin/sh

set -eu

PRESET="default"
RUN_TESTS=0

while [ "$#" -gt 0 ]; do
	case "$1" in
		-p|--preset)
			if [ "$#" -lt 2 ]; then
				echo "Error: --preset requires a value." >&2
				exit 1
			fi
			PRESET="$2"
			shift 2
			;;
		-t|--test)
			RUN_TESTS=1
			shift
			;;
		-h|--help)
			echo "Usage: ./build.sh [OPTIONS]"
			echo ""
			echo "Options:"
			echo "	-p, --preset PRESET	CMake preset (default: default)"
			echo "	-t, --test		Build and run tests"
			echo "	-h, --help		Show this help"
			exit 0
			;;
		*)
			echo "Error: Unknown option '$1'" >&2
			exit 1
			;;
	esac
done

echo "Configuring using preset: $PRESET"
cmake --preset "$PRESET"

echo "Building using preset: $PRESET"
cmake --build --preset "$PRESET"

if [ "$RUN_TESTS" -eq 1 ]; then
	case "$PRESET" in
		default) BUILD_DIR="build/debug" ;;
		release) BUILD_DIR="build/release" ;;
		*) echo "Error: Unknown build directory for preset '$PRESET'." >&2; exit 1 ;;
	esac

	echo "Running tests..."
	ctest --test-dir "$BUILD_DIR" --output-on-failure
fi
