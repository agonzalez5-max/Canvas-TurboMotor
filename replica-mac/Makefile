# Réplica CSP — M0 (esqueleto nativo). Objetivo: `make run`.
APP      := build/ReplicaCSP.app
BIN      := $(APP)/Contents/MacOS/ReplicaCSP
OBJDIR   := build/obj
SRC_CPP  := $(shell find src/core -name '*.cpp')
SRC_MM   := $(shell find src/ui -name '*.mm')
OBJ      := $(patsubst src/%.cpp,$(OBJDIR)/%.o,$(SRC_CPP)) $(patsubst src/%.mm,$(OBJDIR)/%.o,$(SRC_MM))
ARCHS    ?= -arch arm64
CXXFLAGS := -std=c++17 -O2 -g -Wall -Wextra -Wno-unused-parameter -Isrc -MMD -MP
OBJCFLAGS:= -fobjc-arc -fmodules
LDFLAGS  := -framework Cocoa -framework QuartzCore -framework UniformTypeIdentifiers -framework Metal -framework CoreVideo -lz
SIGN_ID  ?= -

.PHONY: all app run clean check test perf selftest bench gate metal uitest

all: app

app: $(BIN)

RESOURCES := $(shell find resources -type f)
$(BIN): $(OBJ) $(RESOURCES)
	@mkdir -p $(APP)/Contents/MacOS $(APP)/Contents/Resources
	cp resources/Info.plist $(APP)/Contents/Info.plist
	rm -rf $(APP)/Contents/Resources/fonts $(APP)/Contents/Resources/frames
	cp -R resources/fonts resources/frames $(APP)/Contents/Resources/
	$(CXX) $(ARCHS) $(OBJ) -o $@ $(LDFLAGS)
	codesign --force --options runtime --sign "$(SIGN_ID)" $(APP)
	@echo "listo: $(APP)"

$(OBJDIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(ARCHS) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/%.o: src/%.mm
	@mkdir -p $(dir $@)
	$(CXX) $(ARCHS) $(CXXFLAGS) $(OBJCFLAGS) -c $< -o $@

run: app
	open $(APP)

check: app test metal
	tests/smoke.sh

test: build/core_test
	./build/core_test

build/core_test: tests/core_test.cpp $(filter-out %main.o,$(OBJ))
	@mkdir -p build
	$(CXX) $(ARCHS) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

metal: build/metal_compare build/metal_perf
	./build/metal_compare

build/metal_compare: tests/metal_compare.mm $(filter-out %main.o,$(OBJ))
	@mkdir -p build
	$(CXX) $(ARCHS) $(CXXFLAGS) $(OBJCFLAGS) tests/metal_compare.mm $(filter-out %main.o,$(OBJ)) -o $@ $(LDFLAGS)

build/metal_perf: tests/metal_perf.mm $(filter-out %main.o,$(OBJ))
	@mkdir -p build
	$(CXX) $(ARCHS) $(CXXFLAGS) $(OBJCFLAGS) tests/metal_perf.mm $(filter-out %main.o,$(OBJ)) -o $@ $(LDFLAGS)

perf: build/perf_stamp
	./build/perf_stamp

selftest: app
	CSP_SELFTEST=1 ./build/ReplicaCSP.app/Contents/MacOS/ReplicaCSP

bench: build/bench_strokes
	./build/bench_strokes
	sips -s format png build/bench_strokes.ppm --out build/bench_strokes.png >/dev/null

# Tarea guiada de F5 con ratón sintético (necesita permisos de Accesibilidad).
uitest: app tests/ui/drag
	tests/ui/task-f5.sh

tests/ui/drag: tests/ui/drag.swift
	swiftc -O $< -o $@

gate: build/gate_stroke
	./build/gate_stroke
	sips -s format png build/gate_stroke.ppm --out build/gate_stroke.png >/dev/null

build/gate_stroke: tests/gate_stroke.cpp $(filter-out %main.o,$(OBJ))
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

build/bench_strokes: tests/bench_strokes.cpp $(filter-out %main.o,$(OBJ))
	@mkdir -p build
	$(CXX) $(ARCHS) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

build/perf_stamp: tests/perf_stamp.cpp $(filter-out %main.o,$(OBJ))
	@mkdir -p build
	$(CXX) $(ARCHS) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -rf build

-include $(OBJ:.o=.d)
