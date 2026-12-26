#include <cstdlib>
#include <iostream>
#include <openssl/opensslv.h>

int main() {
	std::cout << "pqconn server starting..." << std::endl;
	std::cout << "OpenSSL Version: " << OPENSSL_VERSION_TEXT << std::endl;

	return EXIT_SUCCESS;
}
