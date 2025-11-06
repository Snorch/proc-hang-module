obj-m += proc-hang.o

# Set the KDIR to the path of your kernel source or build directory
KDIR := /lib/modules/$(shell uname -r)/build

# Set extra flags for debugging (optional, often defaults to on if KDIR headers have debug info)
EXTRA_CFLAGS += -g -O0

all:
	make -C $(KDIR) M=$(PWD) modules

clean:
	make -C $(KDIR) M=$(PWD) clean
