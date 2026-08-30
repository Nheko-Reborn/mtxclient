#pragma once

/// @file
/// @brief Audio messages.

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#if __has_include(<nlohmann/json_fwd.hpp>)
#include <nlohmann/json_fwd.hpp>
#else
#include <nlohmann/json.hpp>
#endif

#include "mtx/common.hpp"
#include "mtx/events/common.hpp"

namespace mtx {
namespace events {
namespace msg {

//! Content of `m.room.message` with msgtype `m.audio`.
struct Audio
{
    /// @brief A description of the audio or some kind of content description
    /// for accessibility.
    std::string body;
    //! Must be 'm.audio'.
    std::string msgtype;
    //! The matrix URL of the audio clip.
    std::string url;
    //! Metadata for the audio clip referred to in url.
    mtx::common::AudioInfo info;
    //! Encryption members. If present, they replace url.
    std::optional<crypto::EncryptedFile> file;
    //! Relates to for rich replies
    mtx::common::Relations relations;

    //! Mentioned users by this event
    std::optional<mtx::common::Mentions> mentions;

    //! @brief Whether this audio clip is a voice message. (MSC3245)
    //!
    //! Serialized as the presence of an empty `org.matrix.msc3245.voice` object. Clients that
    //! don't understand voice messages fall back to rendering this as a normal audio clip.
    bool voice_message = false;

    //! @brief Amplitudes of the audio clip over time, used to render a waveform. (MSC3246)
    //!
    //! Stored in the `waveform` field of the `org.matrix.msc1767.audio` content block. Values
    //! are in the range [0, 1024]; out of range values are clamped when parsing.
    std::vector<std::uint16_t> waveform;

    friend void from_json(const nlohmann::json &obj, Audio &content);
    friend void to_json(nlohmann::json &obj, const Audio &content);
};

} // namespace msg
} // namespace events
} // namespace mtx
