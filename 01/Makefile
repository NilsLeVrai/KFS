NAME		:= myos
ISO		:= myos.iso

# Directories
SRC_DIR		:= srcs
OBJ_DIR		:= objs
ISO_DIR		:= isodir

# Tools
NASM		:= nasm
UNAME_S		:= $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
CC		:= i686-elf-gcc
GRUB		:= i686-elf-grub-mkrescue
KVM		:= qemu-system-i386 -cdrom
else
CC		:= gcc
GRUB		:= grub-mkrescue
KVM		:= kvm
endif

# Flags
NASMFLAGS	:= -f elf32
CFLAGS          := -m32 -std=gnu99 -ffreestanding -fno-builtin -fno-stack-protector \
                   -fno-pie -nostdlib -nodefaultlibs -MMD -MP
LDFLAGS         := -T linker.ld -m32 -ffreestanding -no-pie -nostdlib -nodefaultlibs \
                   -Wl,--build-id=none

# Find all sources recursively
ASM_SRCS	:= $(shell find $(SRC_DIR) -type f -name '*.asm')
C_SRCS		:= $(shell find $(SRC_DIR) -type f -name '*.c')

# Convert sources/xxx/foo.asm -> objs/xxx/foo.o
ASM_OBJS	:= $(patsubst $(SRC_DIR)/%.asm,$(OBJ_DIR)/%.asm.o,$(ASM_SRCS))
C_OBJS		:= $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(C_SRCS))

OBJS		:= $(ASM_OBJS) $(C_OBJS)


GRUB_MIN	:= --compress=xz --locales= --themes= --fonts= \
		   --install-modules="multiboot normal"

.PHONY: all clean fclean re run iso compress comprun

all: $(ISO)

# --------------------------------------------------
# Linking
# --------------------------------------------------

$(NAME): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

# --------------------------------------------------
# ASM compilation
# --------------------------------------------------

$(OBJ_DIR)/%.asm.o: $(SRC_DIR)/%.asm
	@mkdir -p $(dir $@)
	$(NASM) $(NASMFLAGS) $< -o $@

# --------------------------------------------------
# C compilation
# --------------------------------------------------

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c $< -o $@ $(CFLAGS)

# --------------------------------------------------
# ISO
# --------------------------------------------------

iso: $(ISO)

$(ISO): $(NAME)
	@mkdir -p $(ISO_DIR)/boot
	cp $(NAME) $(ISO_DIR)/boot/$(NAME)
	$(GRUB) -o $(ISO) $(ISO_DIR)

# --------------------------------------------------
# Run
# --------------------------------------------------

run: $(ISO)
	$(KVM) $(ISO)

# --------------------------------------------------
# Cleaning
# --------------------------------------------------

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)
	rm -f $(ISO)
	rm -f $(ISO_DIR)/boot/$(NAME)

re: fclean all

compress: $(NAME)
	@mkdir -p $(ISO_DIR)/boot
	cp $(NAME) $(ISO_DIR)/boot/$(NAME)
	$(GRUB) $(GRUB_MIN) -o $(ISO) $(ISO_DIR)

comprun: compress
	$(KVM) $(ISO)

-include $(C_OBJS:.o=.d)
