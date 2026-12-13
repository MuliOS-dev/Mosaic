CC      = gcc
CFLAGS  = -Wall -Wextra $(shell pkg-config --cflags gtk+-3.0 libnotify libcjson)
LDLIBS  = $(shell pkg-config --libs gtk+-3.0 libnotify libcjson) -lpthread -lm -ldl
OUTFILE = tasks

build: src/main.c
	make clean
	mkdir -p build
	$(CC) $(CFLAGS) src/main.c -o build/$(OUTFILE) $(LDLIBS)

clean:
	rm -rf build

install:
	make build
	sudo mkdir -p /opt/mosaic/tasks
	sudo cp build/tasks /opt/mosaic/tasks
	sudo cp -r resources/ /opt/mosaic/tasks
	sudo cp -r include/ /opt/mosaic/tasks
	sudo ln -s /opt/mosaic/tasks/tasks /bin/mosaic-tasks
	cp tasks.desktop ~/.local/share/applications/tasks.desktop
	chmod +x ~/.local/share/applications/tasks.desktop
	sudo cp -r src/ /opt/mosaic/clock/
	sudo chown "$$(id -un):$$(id -gn)" /opt/mosaic/tasks/include/deftheme

reinstall:
	sudo rm -rf /opt/mosaic/tasks/
	sudo rm -rf /bin/mosaic-tasks
	make install
