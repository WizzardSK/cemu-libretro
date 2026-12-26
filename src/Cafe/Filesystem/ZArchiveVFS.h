#pragma once
#include "Common/VFSFileStream.h"
#include <zarchive/zarchivereader.h>
#include <istream>
#include <streambuf>

// Opens a Wii U archive the same way the rest of Cemu opens a game image:
// through VFSFileStream, so an archive the host application hands over -
// an Android content:// URI behind SAF, say - reads like any other file.
// ZArchiveReader::OpenFromFile would open the path with its own std::ifstream.
//
// ZArchiveReader only seeks, asks for the size and reads whole blocks (under
// its own mutex), so an unbuffered streambuf over the VFS file is enough.
class ZArchiveVFSStreamBuf : public std::streambuf
{
public:
	ZArchiveVFSStreamBuf(VFSFileStream* stream) : m_stream(stream), m_size(stream->GetSize()) {}

protected:
	pos_type seekoff(off_type off, std::ios_base::seekdir dir, std::ios_base::openmode) override
	{
		off_type base = dir == std::ios_base::beg ? 0 : dir == std::ios_base::cur ? (off_type)m_pos : (off_type)m_size;
		off_type pos = base + off;
		if (pos < 0 || (uint64)pos > m_size)
			return pos_type(off_type(-1));
		m_pos = (uint64)pos;
		return pos_type(pos);
	}

	pos_type seekpos(pos_type pos, std::ios_base::openmode mode) override
	{
		return seekoff(off_type(pos), std::ios_base::beg, mode);
	}

	std::streamsize xsgetn(char* s, std::streamsize n) override
	{
		std::streamsize done = 0;
		while (done < n && m_pos < m_size)
		{
			uint32 step = (uint32)std::min<uint64>({(uint64)(n - done), m_size - m_pos, 0x40000000});
			m_stream->SetPosition(m_pos);
			uint32 got = m_stream->readData(s + done, step);
			m_pos += got;
			done += got;
			if (got != step)
				break;
		}
		return done;
	}

	int_type underflow() override
	{
		if (m_pos >= m_size)
			return traits_type::eof();
		m_stream->SetPosition(m_pos);
		if (m_stream->readData(&m_ch, 1) != 1)
			return traits_type::eof();
		setg(&m_ch, &m_ch, &m_ch + 1);
		m_pos++;
		return traits_type::to_int_type(m_ch);
	}

private:
	std::unique_ptr<VFSFileStream> m_stream;
	uint64 m_size;
	uint64 m_pos = 0;
	char m_ch = 0;
};

class ZArchiveVFSStream : public std::istream
{
public:
	ZArchiveVFSStream(VFSFileStream* stream) : std::istream(nullptr), m_buf(stream) { rdbuf(&m_buf); }

private:
	ZArchiveVFSStreamBuf m_buf;
};

// OpenFromStream is in ZArchive master (after 0.1.2). Built against a ZArchive
// without it, archives are read straight from the OS path, as upstream Cemu does.
template<typename Reader = ZArchiveReader>
inline Reader* ZArchive_OpenFromPath(const fs::path& path)
{
	if constexpr (requires(std::unique_ptr<std::istream>&& s) { Reader::OpenFromStream(std::move(s)); })
	{
		VFSFileStream* stream = VFSFileStream::openFile2(path);
		if (!stream)
			return nullptr;
		return Reader::OpenFromStream(std::make_unique<ZArchiveVFSStream>(stream));
	}
	else
		return Reader::OpenFromFile(path);
}
