#ifndef PQCONN_CRYPTO_OPENSSL_KEM_HXX
#define PQCONN_CRYPTO_OPENSSL_KEM_HXX

#include "pqconn/crypto/kem.hxx"

namespace pqconn::crypto::openssl {
	class MlKem768 final : public KEM {
	public:
		KeyPair generate_keypair() override;

		EncapsulationResult encapsulate(
			const PublicKey& public_key
		) override;

		SharedSecret decapsulate(
			const PrivateKey& private_key,
			const CipherText& ciphertext
		) override;
	};
} // namespace pqconn::crypto::openssl

#endif // !PQCONN_CRYPTO_OPENSSL_KEM_HXX
