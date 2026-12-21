# [Member 5 | Yifan Song] Course-style g++ build. Override ONNXRUNTIME_ROOT for other installations.
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
# Find an existing course runtime, including the user's EC2 OnnxModel directory.
ONNX_HEADERS := $(wildcard third_party/onnxruntime/include/onnxruntime_cxx_api.h ../OnnxModel/third_party/onnxruntime/include/onnxruntime_cxx_api.h ../fre6883-*/third_party/onnxruntime/include/onnxruntime_cxx_api.h)
ONNXRUNTIME_ROOT ?= $(or $(patsubst %/include/onnxruntime_cxx_api.h,%,$(firstword $(ONNX_HEADERS))),third_party/onnxruntime)
ONNX_FLAGS = -I"$(ONNXRUNTIME_ROOT)/include"
ONNX_LIBS = -L"$(ONNXRUNTIME_ROOT)/lib" -Wl,-rpath,"$(abspath $(ONNXRUNTIME_ROOT))/lib" -lonnxruntime
SOURCES = main.cpp EventStudy.cpp Earnings.cpp Stock.cpp MarketData.cpp DataUtils.cpp Matrix.cpp Bootstrap.cpp Gnuplot.cpp AnnouncementTimingModel.cpp
HEADERS = $(wildcard *.h)
MODEL_SOURCES = validate_model.cpp Earnings.cpp DataUtils.cpp AnnouncementTimingModel.cpp

.PHONY: all run clean validate-model
all: eventstudy

eventstudy: $(SOURCES) $(HEADERS) Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(ONNX_FLAGS) $(SOURCES) $(LDFLAGS) $(ONNX_LIBS) $(LDLIBS) -lcurl -o $@

validate_model: $(MODEL_SOURCES) $(HEADERS) Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(ONNX_FLAGS) $(MODEL_SOURCES) $(LDFLAGS) $(ONNX_LIBS) $(LDLIBS) -o $@

validate-model: validate_model
	./validate_model

run: eventstudy
	./eventstudy $(ARGS)

clean:
	rm -f eventstudy validate_model

# Portfolio demo with known release times, built independently of ONNX Runtime.
.PHONY: demo
demo: ../build/eventstudy-demo
	python3 demo.py $<

../build/eventstudy-demo: $(filter-out AnnouncementTimingModel.cpp,$(SOURCES)) $(HEADERS) Makefile
	mkdir -p ../build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -DOBSERVED_TIMES_ONLY $(filter %.cpp,$^) $(LDFLAGS) $(LDLIBS) -lcurl -o $@
