BLOOD ?= blood
COMPILER := $(abspath $(shell command -v $(BLOOD)))
export BLOOD_JOBS ?= 2

.PHONY: check lint test example outside installed

check: lint test example

lint:
	$(BLOOD) check .
	$(BLOOD) lint .
	cd example && $(COMPILER) check .

test:
	$(BLOOD) test . --timeout 120

example:
	mkdir -p .build
	cd example && $(COMPILER) build example.main --dev -o ../.build/example
	cd example && ../.build/example > ../.build/actual.txt
	diff -u example/expected.txt .build/actual.txt
	cat .build/actual.txt

outside installed:
	./scripts/consumer.sh "$@" "$(BLOOD)"

ORT_INCLUDE ?= /opt/homebrew/opt/onnxruntime/include/onnxruntime
.PHONY: check-api
check-api:
	$(CC) -std=c11 -fsyntax-only -Werror -I"$(ORT_INCLUDE)" check_api.c

# Exercise the selected compiler even when the workspace pins a different version.
.PHONY: compat
compat: export BLOOD_TOOLCHAIN := local
compat: export BLOOD_NO_VERDICT_CACHE := 1
compat:
	$(BLOOD) --version
	$(MAKE) -j1 check
