# Dependencies: Docker, GCC, GDB, Linux, UV   

all: poc

poc:
	gcc poc.c -o poc -Wl,--dynamic-linker=./lib-25.04/ld-linux-x86-64.so.2 -Wl,-rpath='$$ORIGIN/lib-25.04'

local: poc
	uv run poc.py

debug: poc
	uv run poc.py GDB

remote: poc docker
	uv run poc.py REMOTE

docker:
	docker compose up --build -d

clean:
	rm -f poc
	docker compose down --rmi local

