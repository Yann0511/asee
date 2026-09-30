CONFIG_MODULE_SIG=n

KDIR=../../../build/kvm/

obj-m += asee_mod.o
asee_mod-objs := asee_dev.o asee_sysfs.o

PWD := $(CURDIR)

all:
	make -C $(KDIR) M=$(PWD) modules
clean:
	make -C $(KDIR) M=$(PWD) clean