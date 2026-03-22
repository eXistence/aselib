#include "aseprite_data.hpp"
#include <fstream>
#include <istream>
#include <streambuf>

namespace {
struct membuf : std::streambuf {
    membuf(char* begin, char* end) { this->setg(begin, begin, end); }
};

void loadFromStream(std::istream& in, aselib::AsepriteData& data)
{
    in >> data.m_header;
    data.m_frames.resize(data.m_header.m_number_of_frames);
    for (int frame_index = 0u; frame_index != data.m_header.m_number_of_frames; ++frame_index) {
        in >> data.m_frames[frame_index].m_frame_header;
        data.m_frames[frame_index].m_chunks = parseAllChunks(
            in, data.m_frames[frame_index].m_frame_header.m_number_of_chunks, data.m_header);
    }
}
} // namespace

aselib::AsepriteData::AsepriteData(std::filesystem::path const& file_name)
{
    std::ifstream in { file_name, std::ios::binary };
    if (!in.good()) [[unlikely]] {
        throw std::invalid_argument { "Error opening the file: '" + file_name.string() + "'" };
    }
    loadFromStream(in, *this);
}

aselib::AsepriteData::AsepriteData(std::span<const uint8_t> file_content)
    : AsepriteData(file_content.data(), file_content.size())
{
}

aselib::AsepriteData::AsepriteData(void const* buffer, size_t buffer_size)
{
    membuf sbuf((char*)buffer, (char*)buffer + buffer_size);
    std::istream in(&sbuf);
    loadFromStream(in, *this);
}