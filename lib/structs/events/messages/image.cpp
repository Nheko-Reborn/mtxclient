#include <nlohmann/json.hpp>
#include <string>

#include "mtx/events/messages/image.hpp"

using json = nlohmann::json;

namespace common = mtx::common;

namespace mtx {
namespace events {
namespace msg {

void
from_json(const json &obj, Image &content)
{
    content.body    = obj.value("body", "");
    content.msgtype = obj.at("msgtype").get<std::string>();

    content.url = obj.value("url", "");

    if (obj.find("filename") != obj.end())
        content.filename = obj.at("filename").get<std::string>();

    if (obj.find("format") != obj.end())
        content.format = obj.at("format").get<std::string>();

    if (obj.find("formatted_body") != obj.end())
        content.formatted_body = obj.at("formatted_body").get<std::string>();

    if (obj.find("info") != obj.end())
        content.info = obj.at("info").get<common::ImageInfo>();

    if (obj.find("file") != obj.end())
        content.file = obj.at("file").get<crypto::EncryptedFile>();

    content.relations = common::parse_relations(obj);
    content.mentions  = common::parse_mentions(obj);
}

void
to_json(json &obj, const Image &content)
{
    obj["msgtype"] = "m.image";
    obj["body"]    = content.body;

    if (!content.filename.empty())
        obj["filename"] = content.filename;

    if (!content.formatted_body.empty()) {
        obj["format"]         = mtx::common::FORMAT_MSG_TYPE;
        obj["formatted_body"] = content.formatted_body;
    }

    obj["info"] = content.info;

    if (content.file)
        obj["file"] = content.file.value();
    else
        obj["url"] = content.url;

    common::add_mentions(obj, content.mentions);
    common::apply_relations(obj, content.relations);
}

void
from_json(const json &obj, StickerImage &content)
{
    content.body = obj.value("body", "");

    content.url = obj.value("url", "");

    if (obj.find("info") != obj.end())
        content.info = obj.at("info").get<common::ImageInfo>();

    if (obj.find("file") != obj.end())
        content.file = obj.at("file").get<crypto::EncryptedFile>();

    content.relations = common::parse_relations(obj);
    content.mentions  = common::parse_mentions(obj);
}

void
to_json(json &obj, const StickerImage &content)
{
    obj["body"] = content.body;
    obj["info"] = content.info;

    if (content.file)
        obj["file"] = content.file.value();
    else
        obj["url"] = content.url;

    common::add_mentions(obj, content.mentions);
    common::apply_relations(obj, content.relations);
}

} // namespace msg
} // namespace events
} // namespace mtx
