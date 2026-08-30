SUBDIRS = loader launcher test boot

.PHONY: all clean run boot $(SUBDIRS)

all: loader launcher test boot

loader:
	$(MAKE) -C loader

launcher: loader
	$(MAKE) -C launcher

test: loader
	$(MAKE) -C test

boot:
	$(MAKE) -C boot

clean:
	$(MAKE) -C loader clean
	$(MAKE) -C launcher clean
	$(MAKE) -C test clean
	$(MAKE) -C boot clean
	rm -f bin/*

run: all
	./bin/launch ./test/$(TEST)