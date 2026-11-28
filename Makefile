.PHONY: server client

client:
	gcc src/client.c -o bin/client
	./bin/client


server:
	gcc src/server.c -o bin/server
	./bin/server
