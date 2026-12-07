CPP			= g++
.DEFAULT_GOAL := all
CPPFLAGS	= -I./include -Wextra -Wall -Wpedantic -MMD -MP -g -O2

# folder to store .o files
OUT			= build
SRC			= src

rwildcard = $(foreach d,$(wildcard $(1)*/),$(call rwildcard,$d,$2)) $(wildcard $(1)$2)
CPP_FILES := $(patsubst $(SRC)/%,%,$(call rwildcard,$(SRC)/,*.cpp))

# replaces .cpp extension with .o and adds the build folder path
CPPOBJS := \
	$(foreach file,$(CPP_FILES),$(OUT)/$(file:.cpp=.o))

-include $(CPPOBJS:.o=.d)

# default target
all: CastEngine

$(OUT)/%.o: $(SRC)/%.cpp
	mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -c $< -o $@

CastEngine: $(CPPOBJS)
	rm -f libCastEngine.a
	ar rcs libCastEngine.a $(CPPOBJS)

$(OUT):
	mkdir -p $(OUT)

$(CPPOBJS): | $(OUT)

clean:
	rm -f $(OUT)/*.o $(OUT)/*.d $(CPPOBJS) $(CPPOBJS:.o=.d) libCastEngine.a
