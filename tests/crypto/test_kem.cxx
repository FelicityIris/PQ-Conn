#include <gtest/gtest.h>

#include "pqconn/crypto/openssl/kem.hxx"

#include <stdexcept>

using pqconn::crypto::openssl::MlKem768;

TEST(MlKem768, GenerateCorrectKeySizes) {
	MlKem768 kem;

	const auto keypair = kem.generate_keypair();

	EXPECT_EQ(keypair.public_key.size(), 1184);
	EXPECT_EQ(keypair.private_key.size(), 2400);
}

TEST(MlKem768, EncapsulationAndDecapsulationAgree) {
	MlKem768 kem;

	const auto keypair = kem.generate_keypair();

	const auto encapsulated = kem.encapsulate(keypair.public_key);

	const auto recovered = kem.decapsulate(keypair.private_key, encapsulated.ciphertext);

	EXPECT_EQ(encapsulated.ciphertext.size(), 1088);
	EXPECT_EQ(encapsulated.shared_secret.size(), 32);

	EXPECT_EQ(encapsulated.shared_secret, recovered);
}

TEST(MlKem768, DifferentEncapsulationsProduceDifferentSecrets) {
	MlKem768 kem;

	const auto keypair = kem.generate_keypair();

	const auto first = kem.encapsulate(keypair.public_key);
	const auto second = kem.encapsulate(keypair.public_key);

	EXPECT_NE(first.shared_secret, second.shared_secret);
	EXPECT_NE(first.ciphertext, second.ciphertext);
}

TEST(MlKem768, RejectsInvalidPublicKeyLength) {
	MlKem768 kem;

	pqconn::crypto::PublicKey invalid_key(32);

	EXPECT_THROW(kem.encapsulate(invalid_key), std::invalid_argument);
}

TEST(MlKem768, RejectsInvalidCiphertextLength) {
	MlKem768 kem;

	const auto keypair = kem.generate_keypair();

	pqconn::crypto::CipherText invalid_ciphertext(32);

	EXPECT_THROW(kem.decapsulate(keypair.private_key, invalid_ciphertext), std::invalid_argument);
}

TEST(MlKem768, TamperedCiphertextDoesNotRecoverOriginalSecret) {
	MlKem768 kem;

	const auto keypair = kem.generate_keypair();

	const auto encapsulated = kem.encapsulate(keypair.public_key);

	auto modified_ciphertext = encapsulated.ciphertext;

	modified_ciphertext[0] ^= 0x01;

	const auto recovered = kem.decapsulate(keypair.private_key, modified_ciphertext);

	EXPECT_NE(encapsulated.shared_secret, recovered);
}
