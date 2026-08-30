#include <algorithm>
#include <nlohmann/json.hpp>
#include <string>

#include "mtx/events/messages/audio.hpp"

using json = nlohmann::json;

namespace common = mtx::common;

namespace {
//! Upper bound on waveform amplitudes as defined by MSC3246.
constexpr std::uint16_t max_waveform_amplitude = 1024;
}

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

    content.voice_message = obj.contains("org.matrix.msc3245.voice");

    if (auto audio_details = obj.find("org.matrix.msc1767.audio");
        audio_details != obj.end() && audio_details->is_object()) {
        if (auto waveform = audio_details->find("waveform");
            waveform != audio_details->end() && waveform->is_array()) {
            content.waveform.reserve(waveform->size());
            for (const auto &amplitude : *waveform) {
                if (!amplitude.is_number_integer())
                    continue;

                content.waveform.push_back(static_cast<std::uint16_t>(std::clamp<std::int64_t>(
                  amplitude.get<std::int64_t>(), 0, max_waveform_amplitude)));
            }
        }

        // Some clients only set the duration in the audio details, not in info.
        if (content.info.duration == 0) {
            if (auto duration = audio_details->find("duration");
                duration != audio_details->end() && duration->is_number_unsigned())
                content.info.duration = duration->get<std::uint64_t>();
        }
    }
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

    if (content.voice_message)
        obj["org.matrix.msc3245.voice"] = json::object();

    if (content.voice_message || !content.waveform.empty()) {
        auto audio_details = json::object();

        if (content.info.duration)
            audio_details["duration"] = content.info.duration;
        if (!content.waveform.empty())
            audio_details["waveform"] = content.waveform;

        obj["org.matrix.msc1767.audio"] = audio_details;
    }

    common::add_mentions(obj, content.mentions);
    common::apply_relations(obj, content.relations);
}

} // namespace msg
} // namespace events
} // namespace mtx
