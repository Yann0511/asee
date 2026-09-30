CONFIG_MODULE_SIG=n

KDIR=../../../build/kvm/

obj-m += asee_mod.o 
PWD := $(CURDIR) 

all: 
	make -C $(KDIR) M=$(PWD) modules 
clean: 
	make -C $(KDIR) M=$(PWD) clean