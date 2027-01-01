include ../Makefile.defs

UNAME_S := $(shell uname -s)
UNAME_M := $(shell uname -m)

CXX       := mpicxx
CXXFLAGS  := -std=c++17 -fPIC -I../include
ifneq ($(findstring no-openmp, $(SETTINGS)),)
	LDFLAGS   := -lfftw3_mpi
else
	LDFLAGS   := -lfftw3_mpi -lfftw3_omp -lfftw3
endif

ifeq ($(UNAME_S),Darwin)
	TARGET    := ../lib/libmpi_wrapper.dylib
	CXXFLAGS  += -I/opt/homebrew/include
	LDFLAGS   += -L/opt/homebrew/lib
	LINKFLAGS := -dynamiclib -Wl,-install_name,@rpath/libmpi_wrapper.dylib
else ifeq ($(UNAME_S),Linux)
	TARGET    := ../lib/libmpi_wrapper.so
	LINKFLAGS := --shared -Wl,-soname=libmpi_wrapper.so
else
	$(error Unsupported platform: $(UNAME_S) $(UNAME_M))
endif

.PHONY: all build clean

all: build

build: $(TARGET)

$(TARGET): mpi_wrapper.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(LINKFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -rf $(TARGET)
