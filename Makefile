ifeq ($(OS),Windows_NT)
  ifeq ($(shell uname -s),) # not in a bash-like shell
	CLEANUP = del /F /Q
	MKDIR = mkdir
  else # in a bash-like shell, like msys
	CLEANUP = rm -f
	MKDIR = mkdir -p
  endif
	TARGET_EXTENSION=exe
else
	CLEANUP = rm -f
	MKDIR = mkdir -p
	TARGET_EXTENSION=out
endif

.PHONY: clean
.PHONY: test
.PHONY: compile
.PHONY: install

PATHU = unity/src/
PATHS = src/
PATHT = test/
PATHB = build/
PATHD = build/depends/
PATHO = build/objs/
PATHR = build/results/
OBJS = $(patsubst %,$(PATHO)%,$(_OBJS))

BUILD_PATHS = $(PATHB) $(PATHD) $(PATHO) $(PATHR)

SRCT = $(wildcard $(PATHT)*.c)

COMPILE=gcc -c
LINK=gcc
DEPEND=gcc -MM -MG -MF
CFLAGS=-I. -I$(PATHU) -I$(PATHS) -DTEST
_OBJS = main.o calc.o

RESULTS = $(patsubst $(PATHT)Test%.c,$(PATHR)Test%.txt,$(SRCT) )

PASSED = `grep -s PASS $(PATHR)*.txt`
FAIL = `grep -s FAIL $(PATHR)*.txt`
IGNORE = `grep -s IGNORE $(PATHR)*.txt`

all: test compile install

test: $(BUILD_PATHS) $(RESULTS)
	@echo "-----------------------\nIGNORES:\n-----------------------"
	@echo "$(IGNORE)"
	@echo "-----------------------\nFAILURES:\n-----------------------"
	@echo "$(FAIL)"
	@echo "-----------------------\nPASSED:\n-----------------------"
	@echo "$(PASSED)"
	@echo "\nDONE"

$(PATHR)%.txt: $(PATHB)%.$(TARGET_EXTENSION)
	-./$< > $@ 2>&1

$(PATHB)Test%.$(TARGET_EXTENSION): $(PATHO)Test%.o $(PATHO)%.o $(PATHO)unity.o #$(PATHD)Test%.d
	$(LINK) -o $@ $^

$(PATHO)%.o:: $(PATHT)%.c
	$(COMPILE) $(CFLAGS) $< -o $@

$(PATHO)%.o:: $(PATHS)%.c
	$(COMPILE) $(CFLAGS) $< -o $@

$(PATHO)%.o:: $(PATHU)%.c $(PATHU)%.h
	$(COMPILE) $(CFLAGS) $< -o $@

$(PATHD)%.d:: $(PATHT)%.c
	$(DEPEND) $@ $<

$(PATHB):
	$(MKDIR) $(PATHB)

$(PATHD):
	$(MKDIR) $(PATHD)

$(PATHO):
	$(MKDIR) $(PATHO)

$(PATHR):
	$(MKDIR) $(PATHR)

compile: $(OBJS)

install: $(OBJS)
	$(LINK) -o calc.$(TARGET_EXTENSION) $(OBJS)

format:
	indent -linux $(PATHS)*.c $(PATHS)*.h $(PATHT)*.c
	$(CLEANUP) $(PATHS)*~ $(PATHS)*~ $(PATHT)*~

clean:
	$(CLEANUP) $(PATHO)*.o
	$(CLEANUP) $(PATHB)*.$(TARGET_EXTENSION)
	$(CLEANUP) $(PATHR)*.txt
	$(CLEANUP) calc.$(TARGET_EXTENSION)

.PRECIOUS: $(PATHB)Test%.$(TARGET_EXTENSION)
.PRECIOUS: $(PATHD)%.d
.PRECIOUS: $(PATHO)%.o
.PRECIOUS: $(PATHR)%.txt

SANITIZE=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
TEST_CFLAGS=$(CFLAGS) -std=c11 -Wall -Wextra -g
TEST_NAMES=$(patsubst $(PATHT)%.c,%,$(SRCT))
SAN_TESTS=$(patsubst %,$(PATHB)san_%.$(TARGET_EXTENSION),$(TEST_NAMES))
VG_TESTS=$(patsubst %,$(PATHB)vg_%.$(TARGET_EXTENSION),$(TEST_NAMES))

.PHONY: sanitize valgrind

sanitize: $(SAN_TESTS)
	@for t in $(SAN_TESTS); do ./$$t || exit 1; done

valgrind: $(VG_TESTS)
	@for t in $(VG_TESTS); do valgrind --leak-check=full --error-exitcode=1 ./$$t || exit 1; done

$(PATHB)san_Test%.$(TARGET_EXTENSION): $(PATHT)Test%.c $(PATHS)%.c $(PATHU)unity.c | $(PATHB)
	$(LINK) $(TEST_CFLAGS) $(SANITIZE) $^ -o $@

$(PATHB)vg_Test%.$(TARGET_EXTENSION): $(PATHT)Test%.c $(PATHS)%.c $(PATHU)unity.c | $(PATHB)
	$(LINK) $(TEST_CFLAGS) $^ -o $@
