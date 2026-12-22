#include <nlohmann/json.hpp>
#include <string>

#include "mtx/events/messages/audio.hpp"

using json = nlohmann::json;

namespace common = mtx::common;

namespace mtx {
namespace events {
namespace msg {

void
from_json(const json &obj, Audio &content)
{
    content.body    = obj.at("body").get<std::string>();
    content.msgtype = obj.at("msgtype").get<std::string>();

    if (obj.find("url") != obj.end())
        content.url = obj.at("url").get<std::string>();

    if (obj.find("info") != obj.end())
        content.info = obj.at("info").get<common::AudioInfo>();

    if (obj.find("file") != obj.end())
        content.file = obj.at("file").get<crypto::EncryptedFile>();

    content.relations = common::parse_relations(obj);
    content.mentions  = common::parse_mentions(obj);

    // Voice message flags (MSC3245 / MSC2516). Empty objects are rendering
    // hints, so only their presence matters.
    content.voice = false;
    if (obj.find("m.voice") != obj.end() ||
        obj.find("org.matrix.msc3245.voice") != obj.end() ||
        obj.find("org.matrix.msc2516.voice") != obj.end())
        content.voice = true;

    // MSC1767 extensible audio block used to transport the waveform.
    // Prefer it over the info block, if it is present.
    if (auto it = obj.find("org.matrix.msc1767.audio");
        it != obj.end() && it->is_object() && it->find("waveform") != it->end() &&
        (*it)["waveform"].is_array() && !content.info.waveform)
        content.info.waveform = (*it)["waveform"].get<std::vector<uint64_t>>();
}

void
to_json(json &obj, const Audio &content)
{
    obj["msgtype"] = "m.audio";
    obj["body"]    = content.body;
    obj["info"]    = content.info;

    if (content.file)
        obj["file"] = content.file.value();
    else
        obj["url"] = content.url;

    common::add_mentions(obj, content.mentions);
    common::apply_relations(obj, content.relations);

    if (content.voice) {
        // Rendering hints for voice messages: the MSC3245 key and
        // m.voice, the spec track name of the same hint.
        obj["m.voice"]                  = json::object();
        obj["org.matrix.msc3245.voice"] = json::object();

        // MSC1767 extensible event equivalents, so clients that only
        // understand those still get a proper text fallback and waveform.
        obj["org.matrix.msc1767.text"] = content.body;

        json audio_block               = json::object();
        audio_block["duration"]        = content.info.duration;
        if (content.info.waveform)
            audio_block["waveform"] = content.info.waveform.value();
        obj["org.matrix.msc1767.audio"] = audio_block;
    }
}

} // namespace msg
} // namespace events
} // namespace mtx
