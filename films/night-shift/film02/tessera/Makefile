# Local edit loop. Production builds also start clean with sh build.sh.
# $CXX wins. Otherwise clang++, then g++.
CXX ?= $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
ifneq ($(shell uname -s),Darwin)
$(error This camera uses Apple Core Text and Core Graphics. It builds on macOS. See README.md under Linux.)
endif
D := .objects
O := $(addprefix $(D)/,camera.o atelier.o hotel.o render.o geometry.o)
CXXFLAGS := -std=c++17 -O3 -ffast-math -fno-math-errno -DNDEBUG -I../lobby -MMD -MP
LDFLAGS := -framework CoreText -framework CoreGraphics -framework CoreFoundation
render: $(O)
	$(CXX) $(LDFLAGS) $^ -o $(D)/render
	mv $(D)/render $@
$(D)/%.o: %.cpp | $(D)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(D)/geometry.o: ../lobby/geometry.cpp | $(D)
	$(CXX) $(CXXFLAGS) -c $< -o $@
$(D):
	mkdir -p $(D)
-include $(O:.o=.d)

marks: $(D)/test_marks.o $(D)/camera.o $(D)/atelier.o $(D)/geometry.o
	$(CXX) $^ -o $(D)/marks
	$(D)/marks
-include $(D)/test_marks.d
.PHONY: marks
