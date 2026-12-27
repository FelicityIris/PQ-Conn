#include "pqconn/crypto/openssl/kem.hxx"

#include <openssl/evp.h>
#include <openssl/err.h>

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>


namespace pqconn::crypto::openssl {
	namespace {
		constexpr char ALGORITHM[] = "ML-KEM-768";

		/* Standardized ML-KEM 768 sizes from FIPS 203 */
		constexpr std::size_t PUBLIC_KEY_SIZE = 1184;
		constexpr std::size_t PRIVATE_KEY_SIZE = 2400;
		constexpr std::size_t CIPHERTEXT_SIZE = 1088;
		constexpr std::size_t SHARED_SECRET_SIZE = 32;

		using PKeyPtr = std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)>;
		using PKeyCtxPtr = std::unique_ptr<
			EVP_PKEY_CTX,
			decltype(&EVP_PKEY_CTX_free)
		>;

		[[noreturn]] void throw_openssl_error(const char* operation) {
			const unsigned long error = ERR_get_error();

			if (error == 0) {
				throw std::runtime_error(
					std::string(operation) + " failed"
				);
			}

			char buffer[256]{};
			ERR_error_string_n(error, buffer, sizeof(buffer));

			throw std::runtime_error(
					std::string(operation) + ": " + buffer
			);
		}
	}

	KeyPair MlKem768::generate_keypair() {
		PKeyPtr key(
			EVP_PKEY_Q_keygen(
				nullptr,
				nullptr,
				ALGORITHM
			),
			EVP_PKEY_free
		);

		if (!key) {
			throw_openssl_error("ML-KEM key generation");
		}

		KeyPair result;

		size_t public_length = 0;
		size_t private_length = 0;

		if (
			EVP_PKEY_get_raw_public_key(key.get(), nullptr,	&public_length) <= 0 ||
			EVP_PKEY_get_raw_private_key(key.get(), nullptr, &private_length) <= 0
		) {
			throw_openssl_error("ML-KEM key size query");
		}

		result.public_key.resize(public_length);
		result.private_key.resize(private_length);

		if (
			EVP_PKEY_get_raw_public_key(key.get(), result.public_key.data(), &public_length) <= 0 ||
			EVP_PKEY_get_raw_private_key(key.get(), result.private_key.data(), &private_length) <= 0
		) {
			throw_openssl_error("ML-KEM key export");
		}

		result.public_key.resize(public_length);
		result.private_key.resize(private_length);

		return result;
	}

	EncapsulationResult MlKem768::encapsulate(const PublicKey& public_key) {
		if (public_key.size() != PUBLIC_KEY_SIZE) {
			throw std::invalid_argument("Invalid ML-KEM 768 public key length");
		}

		PKeyPtr key(
			EVP_PKEY_new_raw_public_key_ex(
				nullptr,
				ALGORITHM,
				nullptr,
				public_key.data(),
				public_key.size()
			),
			EVP_PKEY_free
		);

		if (!key) {
			throw_openssl_error("ML-KEM public key import");
		}

		PKeyCtxPtr context(
			EVP_PKEY_CTX_new_from_pkey(
				nullptr,
				key.get(),
				nullptr
			),
			EVP_PKEY_CTX_free
		);

		if (!context) {
			throw_openssl_error("ML-KEM context creation");
		}

		if (EVP_PKEY_encapsulate_init(context.get(), nullptr) <= 0) {
			throw_openssl_error("ML-KEM encapsulation initialization");
		}

		EncapsulationResult result;

		size_t ciphertext_length = 0;
		size_t secret_length = 0;

		if (
			EVP_PKEY_encapsulate(
				context.get(),
				nullptr,
				&ciphertext_length,
				nullptr,
				&secret_length
			) <= 0
		) {
			throw_openssl_error("ML-KEM encapsulation size query");
		}

		result.ciphertext.resize(ciphertext_length);
		result.shared_secret.resize(secret_length);

		if (
			EVP_PKEY_encapsulate(
				context.get(),
				result.ciphertext.data(),
				&ciphertext_length,
				result.shared_secret.data(),
				&secret_length
			) <= 0
		) {
			throw_openssl_error("ML-KEM encapsulation");
		}

		result.ciphertext.resize(ciphertext_length);
		result.shared_secret.resize(secret_length);

		return result;
	}

	SharedSecret MlKem768::decapsulate(
		const PrivateKey& private_key,
		const CipherText& ciphertext
	) {
		if (private_key.size() != PRIVATE_KEY_SIZE) {
			throw std::invalid_argument("Invalid ML-KEM 768 private key length");
		}

		if (ciphertext.size() != CIPHERTEXT_SIZE) {
			throw std::invalid_argument("Invalid ML-KEM 768 ciphertext length");
		}

		PKeyPtr key(
			EVP_PKEY_new_raw_private_key_ex(
				nullptr,
				ALGORITHM,
				nullptr,
				private_key.data(),
				private_key.size()
			),
			EVP_PKEY_free
		);

		if (!key) {
			throw_openssl_error("ML-KEM private key import");
		}

		PKeyCtxPtr context(
			EVP_PKEY_CTX_new_from_pkey(
				nullptr,
				key.get(),
				nullptr
			),
			EVP_PKEY_CTX_free
		);

		if (!context) {
			throw_openssl_error("ML-KEM context creation");
		}

		if (EVP_PKEY_decapsulate_init(context.get(), nullptr) <= 0) {
			throw_openssl_error("ML-KEM decapsulation initialization");
		}

		size_t secret_length = 0;

		if (
			EVP_PKEY_decapsulate(
				context.get(),
				nullptr,
				&secret_length,
				ciphertext.data(),
				ciphertext.size()
			) <= 0
		) {
			throw_openssl_error("ML-KEM decapsulation size query");
		}

		SharedSecret secret(secret_length);

		if (
			EVP_PKEY_decapsulate(
				context.get(),
				secret.data(),
				&secret_length,
				ciphertext.data(),
				ciphertext.size()
			) <= 0
		) {
			throw_openssl_error("ML-KEM decapsulation");
		}

		secret.resize(secret_length);

		return secret;
	}
} // namespace pqconn::crypto::openssl
