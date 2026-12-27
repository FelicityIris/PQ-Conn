#ifndef PQCONN_CRYPTO_KEM_HXX
#define PQCONN_CRYPTO_KEM_HXX

#include "pqconn/crypto/types.hxx"

namespace pqconn::crypto {
	class KEM {
	public:
		virtual ~KEM() = default;

		virtual KeyPair generate_keypair() = 0;

		virtual EncapsulationResult encapsulate(const PublicKey& public_key) = 0;

		virtual SharedSecret decapsulate(
				const PrivateKey& private_key,
				const CipherText& ciphertext
		) = 0;
	};
} // namespace pqconn::crypto

#endif // !PQCONN_CRYPTO_KEM_HXX
