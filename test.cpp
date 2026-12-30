#include <arpa/inet.h>
#include <cstddef>
#include <fcntl.h>
#include <netinet/in.h>
#include <string>
#include <sys/_endian.h>
#include <sys/_types/_ssize_t.h>
#include <sys/fcntl.h>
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
	int log_fd = open("messages.log", O_WRONLY | O_CREAT | O_APPEND, 0644);

	if (log_fd == -1) {
		perror("open");
		return 1;
	}

	std::cout << "waiting for a caller..." << std::endl;
	int client_fd = accept(listen_fd, nullptr, nullptr);

	if (client_fd == -1) {
		perror("accept");
		return 1;
	}

	std::cout << "caller connected, client_fd = " << client_fd << std::endl;

	char buffer[4];
	std::string pending;
	while (true) {
		ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer));

		if (bytes_read == -1) {
			perror("read");
			return 1;
		}

		if (bytes_read == 0) {
			std::cout << "caller hung up" << std::endl;
			break;
		} else {
			pending.append(buffer, bytes_read);
			size_t newline_pos = pending.find('\n');
			while (newline_pos != std::string::npos) {
				std::string message = pending.substr(0, newline_pos);
				std::cout << "message: " << message << std::endl;
				std::string line = message + '\n';
				ssize_t written = write(log_fd, line.data(), line.size());

				if (written == -1) {
					perror("write");
					return 1;
				}
				pending.erase(0, newline_pos + 1);
				newline_pos = pending.find('\n');
			}
			std::cout << "received " << bytes_read << " bytes: ";
			std::cout.write(buffer, bytes_read);
		}
	}

	close(client_fd);
	close(log_fd);
	close(listen_fd);
	return 0;
}
