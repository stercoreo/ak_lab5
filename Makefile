obj-m := hello1.o hello2.o

# Додаємо шлях до inc для пошуку hello1.h
ccflags-y += -I$(src)/inc

# Шлях до поточного ядра
KDIR = /lib/modules/$(shell uname -r)/build

PWD := $(shell pwd)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
