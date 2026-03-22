#ifndef ASELIB_ASEPRITE_DATA_HPP
#define ASELIB_ASEPRITE_DATA_HPP

#include <aselib/aseprite_header.hpp>
#include <aselib/frame_data.hpp>
#include <filesystem>
#include <vector>
#include <span>

namespace aselib {

class AsepriteData {
public:
    explicit AsepriteData(std::filesystem::path const& file_name);
    explicit AsepriteData(std::span<const uint8_t> file_content);
    AsepriteData(void const* file_content_ptr, size_t file_content_size);

    AsepriteHeader m_header {};
    std::vector<FrameData> m_frames {};
};

} // namespace aselib
#endif // ASELIB_ASEPRITE_DATA_HPP
