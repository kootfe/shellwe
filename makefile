AS := as # assembler
CC := gcc # compiler

CFLAGS := -Wall -Wextra
ASFLAGS :=
LDFLAGS :=

BUILD_DIR := build
TARGET := sw

C_SRC := $(shell find . -type f -name "*.c" ! -name "dbg_*")
S_SRC := $(shell find . -type f -name "*.s" ! -name "dbg_*")

C_OBJ := $(patsubst ./%, $(BUILD_DIR)/%, $(C_SRC:.c=.o))
S_OBJ := $(patsubst ./%, $(BUILD_DIR)/%, $(S_SRC:.s=.o))

OBJS := $(C_OBJ) $(S_OBJ)

all: $(TARGET)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(OBJS:.o=.d)

.PHONY: all clean
