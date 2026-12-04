CPP			= g++
.DEFAULT_GOAL := all
CPPFLAGS	= -I./include -Wextra -Wall -Wpedantic -MMD -MP -g

# folder to store .o files
OUT			= build
SRC			= src

# all the .cpp files in the src folder
CPP_FILES := $(subst src/,$(empty),$(wildcard $(SRC)/*.cpp))

# replaces .cpp extension with .o and adds the build folder path
CPPOBJS := \
	$(foreach file,$(CPP_FILES),$(OUT)/$(file:.cpp=.o))

-include $(CPPOBJS:.o=.d)

# default target
all: CastEngine

$(OUT)/%.o: $(SRC)/%.cpp
	$(CPP) $(CPPFLAGS) -c $< -o $@

CastEngine: $(CPPOBJS)
	ar rcs libCastEngine.a $(CPPOBJS)

$(OUT):
	mkdir -p $(OUT)

$(CPPOBJS): | $(OUT)

clean:
	rm -f $(OUT)/*.o $(OUT)/*.d libCastEngine.a
