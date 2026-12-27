#ifndef PQCONN_CRYPTO_TYPES_HXX
#define PQCONN_CRYPTO_TYPES_HXX

#include <cstdint>
#include <vector>

namespace pqconn::crypto {
	using Byte = std::uint8_t;
	using ByteArray = std::vector<Byte>;

	using PublicKey = ByteArray;
	using PrivateKey = ByteArray;
	using CipherText = ByteArray;
	using SharedSecret = ByteArray;
	using Signature = ByteArray;

	struct KeyPair {
		PublicKey public_key;
		PrivateKey private_key;
	};

	struct EncapsulationResult {
		CipherText ciphertext;
		SharedSecret shared_secret;
	};
} // namespace pqconn::crypto

#endif // !PQCONN_CRYPTO_TYPES_HXX
