#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/_endian.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <iostream>

int main() {
	int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_fd == -1) {
		perror("socket");
		return 1;
	}
	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_port = htons(9000);
	addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	int result =
		bind(listen_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
	if (result == -1) {
		perror("bind");
		return 1;
	}

	if (listen(listen_fd, 16) == -1) {
		perror("listen");
		return 1;
	}

	std::cout << "listening on 9000, press Enter to quit" << std::endl;
	std::cin.get();
	close(listen_fd);
	return 0;
}
