CC=gcc
PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin

nekofetch: main.c
	$(CC) main.c -o nekofetch
	./nekofetch

install: nekofetch
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 nekofetch $(DESTDIR)$(BINDIR)/nekofetch

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/nekofetch

clean:
	rm -f nekofetch

.PHONY: install uninstall clean
