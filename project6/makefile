CXX=clang++
CXX_FLAGS=-std=c++20 -O2 -Wall -Wextra -Wno-experimental-header-units
CXX_HEADER_FLAGS=-Wno-pragma-system-header-outside-header -xc++-system-header\
				 --precompile

.PHONY: default clean

default: counters

clean:
	rm -f *.pch *.o *.pcm counters

%.pcm: %.cppm
	$(CXX) $(CXX_FLAGS) -fprebuilt-module-path=. --precompile $*.cppm\
			$(patsubst %,-fmodule-file=%, $(filter %.pch, $^)) -o $@

%.o: %.pcm
	$(CXX) $(CXX_FLAGS) -fprebuilt-module-path=. -c $*.pcm -o $@

%.pch:
	$(CXX) $(CXX_FLAGS) $(CXX_HEADER_FLAGS) $* -o $@

#Remove unnecessery warnings.
functional.pch:
	$(CXX) $(CXX_FLAGS) $(CXX_HEADER_FLAGS) -Wno-ambiguous-ellipsis \
		functional -o functional.pch
charconv.pch:
	$(CXX) $(CXX_FLAGS) $(CXX_HEADER_FLAGS) -Wno-unused-value \
		charconv -o charconv.pch

COUNTERS=$(wildcard *counter.cppm)
PRE_COMPILED_COUNTERS=$(COUNTERS:.cppm=.pcm)
COMPILED_COUNTERS=$(COUNTERS:.cppm=.o)

%: %.o
	$(CXX) $(CXX_FLAGS) $^ -o $@

counters: $(COMPILED_COUNTERS) counters.o counter_manager.o wrong_line.o\
		  safe_read.o

$(filter-out counter.pcm, $(PRE_COMPILED_COUNTERS)): counter.pcm

counter.pcm: algorithm.pch cstdint.pch functional.pch
fibbonaci_counter.pcm: cstdint.pch cstddef.pch algorithm.pch vector.pch\
					   functional.pch
geodec_counter.pcm: cstdint.pch cstddef.pch algorithm.pch vector.pch\
					   functional.pch
modulo_counter.pcm: cstdint.pch algorithm.pch functional.pch
counter_manager.pcm: unordered_map.pch cstdint.pch memory.pch utility.pch\
			 iostream.pch algorithm.pch vector.pch wrong_line.pcm counter.pcm
safe_read.pcm: cstdint.pch array.pch string.pch charconv.pch algorithm.pch\
			   wrong_line.pcm
counters.pcm: $(PRE_COMPILED_COUNTERS) safe_read.pcm counter_manager.pcm\
			wrong_line.pcm cstddef.pch array.pch iostream.pch\
			memory.pch string.pch
