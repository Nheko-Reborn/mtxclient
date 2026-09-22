#include "mtx/secret_storage.hpp"

#include <nlohmann/json.hpp>

namespace mtx {
namespace secret_storage {

namespace {
//! Read an optional string field. Both an absent key and an explicit JSON
//! `null` are treated as "not set": some clients store `name: null` instead of
//! omitting it, and nlohmann's value() throws type_error.302 on null.
std::string
optional_string(const nlohmann::json &obj, const char *key)
{
    if (auto it = obj.find(key); it != obj.end() && !it->is_null())
        return it->get<std::string>();
    return {};
}
} // namespace

void
to_json(nlohmann::json &obj, const AesHmacSha2EncryptedData &data)
{
    obj["iv"]         = data.iv;
    obj["ciphertext"] = data.ciphertext;
    obj["mac"]        = data.mac;
}

void
from_json(const nlohmann::json &obj, AesHmacSha2EncryptedData &data)
{
    data.iv         = obj.at("iv").get<std::string>();
    data.ciphertext = obj.at("ciphertext").get<std::string>();
    data.mac        = obj.at("mac").get<std::string>();
}

void
to_json(nlohmann::json &obj, const Secret &secret)
{
    obj["encrypted"] = secret.encrypted;
}

void
from_json(const nlohmann::json &obj, Secret &secret)
{
    secret.encrypted = obj.at("encrypted").get<decltype(secret.encrypted)>();
}

void
to_json(nlohmann::json &obj, const PBKDF2 &desc)
{
    obj["algorithm"]  = desc.algorithm;
    obj["salt"]       = desc.salt;
    obj["iterations"] = desc.iterations;
    obj["bits"]       = desc.bits;
}

void
from_json(const nlohmann::json &obj, PBKDF2 &desc)
{
    desc.algorithm  = obj.at("algorithm").get<std::string>();
    desc.salt       = obj.at("salt").get<std::string>();
    desc.iterations = obj.at("iterations").get<uint32_t>();
    desc.bits       = obj.value("bits", std::uint32_t{256});
}

void
to_json(nlohmann::json &obj, const AesHmacSha2KeyDescription &desc)
{
    obj["name"]      = desc.name;
    obj["algorithm"] = desc.algorithm;

    if (desc.passphrase)
        obj["passphrase"] = desc.passphrase.value();
    if (!desc.iv.empty())
        obj["iv"] = desc.iv;
    if (!desc.mac.empty())
        obj["mac"] = desc.mac;

    if (!desc.signatures.empty())
        obj["signatures"] = desc.signatures;
}

void
from_json(const nlohmann::json &obj, AesHmacSha2KeyDescription &desc)
{
    // `name` is optional. It may be absent (old Riot) or explicitly null.
    desc.name      = optional_string(obj, "name");
    desc.algorithm = obj.at("algorithm").get<std::string>();

    if (auto it = obj.find("passphrase"); it != obj.end() && !it->is_null())
        desc.passphrase = it->get<PBKDF2>();
    desc.iv  = optional_string(obj, "iv");
    desc.mac = optional_string(obj, "mac");

    if (auto it = obj.find("signatures"); it != obj.end() && !it->is_null())
        desc.signatures = it->get<decltype(desc.signatures)>();
}
}
}
