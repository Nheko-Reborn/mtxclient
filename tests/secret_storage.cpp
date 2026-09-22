#include <gtest/gtest.h>

#include <mtx/secret_storage.hpp>

#include <nlohmann/json.hpp>

using namespace mtx::secret_storage;

TEST(MatrixSecretStorage, AesHmacSha2KeyDescriptionNameNull)
{
    // Some clients store `name: null` instead of omitting the key. This used to
    // throw nlohmann::json::type_error.302 and silently abort verification.
    nlohmann::json data = R"({
	  "name": null,
	  "algorithm": "m.secret_storage.v1.aes-hmac-sha2",
	  "iv": "KChWp6WgaUVO2R5e8VROyQ",
	  "mac": "tGwf+DgAg1F0MAdnT7TzWDi1hz8EBR0N4i//xJSBgzk"
	})"_json;

    AesHmacSha2KeyDescription desc;
    ASSERT_NO_THROW(desc = data.get<AesHmacSha2KeyDescription>());

    EXPECT_EQ(desc.name, "");
    EXPECT_EQ(desc.algorithm, "m.secret_storage.v1.aes-hmac-sha2");
    EXPECT_EQ(desc.iv, "KChWp6WgaUVO2R5e8VROyQ");
    EXPECT_FALSE(desc.passphrase.has_value());
}

TEST(MatrixSecretStorage, AesHmacSha2KeyDescriptionNameAbsent)
{
    nlohmann::json data = R"({
	  "algorithm": "m.secret_storage.v1.aes-hmac-sha2",
	  "iv": "x",
	  "mac": "y"
	})"_json;

    AesHmacSha2KeyDescription desc;
    ASSERT_NO_THROW(desc = data.get<AesHmacSha2KeyDescription>());

    EXPECT_EQ(desc.name, "");
}

TEST(MatrixSecretStorage, AesHmacSha2KeyDescriptionNamePresent)
{
    nlohmann::json data = R"({
	  "name": "my key",
	  "algorithm": "m.secret_storage.v1.aes-hmac-sha2",
	  "iv": "x",
	  "mac": "y"
	})"_json;

    AesHmacSha2KeyDescription desc;
    ASSERT_NO_THROW(desc = data.get<AesHmacSha2KeyDescription>());

    EXPECT_EQ(desc.name, "my key");
}

TEST(MatrixSecretStorage, AesHmacSha2KeyDescriptionPassphraseNull)
{
    nlohmann::json data = R"({
	  "name": null,
	  "algorithm": "m.secret_storage.v1.aes-hmac-sha2",
	  "passphrase": null,
	  "iv": "x",
	  "mac": "y"
	})"_json;

    AesHmacSha2KeyDescription desc;
    ASSERT_NO_THROW(desc = data.get<AesHmacSha2KeyDescription>());

    EXPECT_FALSE(desc.passphrase.has_value());
}

TEST(MatrixSecretStorage, AesHmacSha2KeyDescriptionPassphrasePresent)
{
    nlohmann::json data = R"({
	  "name": null,
	  "algorithm": "m.secret_storage.v1.aes-hmac-sha2",
	  "passphrase": {
	    "algorithm": "m.pbkdf2",
	    "salt": "AAAA",
	    "iterations": 500000
	  },
	  "iv": "x",
	  "mac": "y"
	})"_json;

    AesHmacSha2KeyDescription desc;
    ASSERT_NO_THROW(desc = data.get<AesHmacSha2KeyDescription>());

    ASSERT_TRUE(desc.passphrase.has_value());
    EXPECT_EQ(desc.passphrase->algorithm, "m.pbkdf2");
    EXPECT_EQ(desc.passphrase->salt, "AAAA");
    EXPECT_EQ(desc.passphrase->iterations, 500000u);
    EXPECT_EQ(desc.passphrase->bits, 256u);
}
