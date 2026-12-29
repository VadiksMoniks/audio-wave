#include "WAVFormat.hpp"
#include <cstring>
namespace SoundSys{
    WAVFormat::WAVFormat(const std::filesystem::path& path)
    {
        file.open(path, std::ios_base::binary);

        if (!file)
            throw std::runtime_error("Can't open file\n");

        file.seekg(0, file.end);
        inner_buffer.resize(file.tellg());
        file.seekg(0, file.beg);
        file.read((char*)inner_buffer.data(), inner_buffer.size());
    }

    WAVFormat::~WAVFormat()
    {

    }

    Core::SDL_Config WAVFormat::open()
    {
        Core::SDL_Config config = {0};
        char chunkId[4];
        u32 totaDataChunkSize;
        char format[4];
        char subchunkId[4];
        u32 subchunkSize;
        
        u16 blockAlign;
        
        char subchunk2Id[4];
        u32 subchunk2Size;

        this->readChar(chunkId, 4);

        if(std::strncmp(chunkId, "RIFF", 4) != 0)
        {
            if(std::strncmp(chunkId, "RIFX", 4) == 0)
            {
                BigEndianess = true;
            }
            else{
                throw std::runtime_error("Wrong type of file\n");
            }
        }
        this->readU32(totaDataChunkSize);

        this->readChar(format, 4);
        if(std::strncmp(format, "WAVE", 4) != 0)
            throw std::runtime_error("Wrong format of file\n");

        u64 eof = current_position + totaDataChunkSize;
        u64 min_chunk_size = 8;
        //ЧТОБЫ ЦИКЛ ТОЧНО ПРЕКРАЩАЛСЯ, ЕСЛИ ДАННЫХ ОСТАЛОСЬ МЕНЬШЕ ЧЕМ 8(chunkName, chunkSize)
        while(current_position + min_chunk_size < eof)
        {
            this->readChar(subchunkId, 4);
            this->readU32(subchunkSize);
            u32 endOfChunk = current_position + (subchunkSize + subchunkSize % 2);

            if(strncmp(subchunkId, "fmt ", 4) == 0)
            {
                this->readU16(config.audioFormat);
                this->readU16(config.numChannels);
                this->readU32(config.sampleRate);
                this->readU32(config.byte_rate);
                this->readU16(blockAlign);
                this->readU16(config.bitsPerSample);
            }
            else if(strncmp(subchunkId, "data", 4) == 0)
            {
                dataChunk_start_position = current_position;
                dataChunk_size = subchunkSize;
            }

            current_position = endOfChunk;
                
        }

        if(dataChunk_size == 0 || dataChunk_start_position == 0 || config.sampleRate == 0)
        {
            throw std::runtime_error("Broken format\n");
        }

        current_position = dataChunk_start_position;
        return config;
    }

    void WAVFormat::readChar(char* buffer, u32 size_to_read)
    {   
       std::memcpy(buffer, (char*)inner_buffer.data() + current_position, size_to_read);
       current_position += size_to_read;
    }

    //ТУТ СОБИРАЕТЬСЯ ЧИСЛО ИЗ БАЙТ И ПЕРЕВОРАЧИВАЕТЬСЯ, ЕСЛИ ЭТО BIG-ENDIANES
    void WAVFormat::readU16(u16& buffer)
    {
        u8 tmp_buffer[2];
        std::memcpy((char*)tmp_buffer, (char*)inner_buffer.data() + current_position, 2);
        current_position += 2;

        if(BigEndianess == true)
        {
            buffer = 
                    (static_cast<u16>(tmp_buffer[0]) << 8) | 
                    (static_cast<u16>(tmp_buffer[1]));
        }
        else{
            buffer = 
                    (static_cast<u16>(tmp_buffer[0])) | 
                    (static_cast<u16>(tmp_buffer[1]) << 8);
        }
    }
    //ТУТ СОБИРАЕТЬСЯ ЧИСЛО ИЗ БАЙТ И ПЕРЕВОРАЧИВАЕТЬСЯ, ЕСЛИ ЭТО BIG-ENDIANES
    void WAVFormat::readU32(u32& buffer)
    {
        u8 tmp_buffer[4];
        std::memcpy((char*)tmp_buffer, (char*)inner_buffer.data() + current_position, 4);
        current_position += 4;
        
        if(BigEndianess == true)
        {
            buffer = 
                    (static_cast<u32>(tmp_buffer[0]) << 24) |
                    (static_cast<u32>(tmp_buffer[1]) << 16) |
                    (static_cast<u32>(tmp_buffer[2]) << 8)  |
                    (static_cast<u32>(tmp_buffer[3]));
        }
        else{
            buffer = 
                    (static_cast<u32>(tmp_buffer[0]))       |
                    (static_cast<u32>(tmp_buffer[1]) << 8)  |
                    (static_cast<u32>(tmp_buffer[2]) << 16) |
                    (static_cast<u32>(tmp_buffer[3]) << 24);
        }
    }

    u32 WAVFormat::readPCM(u8* buffer, const u32 MAX_QUEUE)
    {
        u32 extracted_bytes;
        if(current_position < dataChunk_size)
        {
            if(current_position + MAX_QUEUE < dataChunk_size){
                std::memcpy((char*)buffer, (char*)inner_buffer.data() + current_position, MAX_QUEUE);
                current_position += MAX_QUEUE;
                extracted_bytes = MAX_QUEUE;
            }
            else{
                std::memcpy((char*)buffer, (char*)inner_buffer.data() + current_position, dataChunk_size - current_position);
                current_position += dataChunk_size - current_position;
                extracted_bytes = dataChunk_size - current_position;
            }
            return extracted_bytes;
        }
        else{
            current_position = 0;
            return 0;
        }
    }

    void WAVFormat::setPosition(const u32 position)
    {
        current_position = position;
    }

    u32 WAVFormat::getChunkSize() const noexcept
    {
        return dataChunk_size;
    }

    u32 WAVFormat::getCurrentPosition() const noexcept
    {
        return current_position;
    }

    void WAVFormat::repeat()
    {
        current_position = dataChunk_start_position;
    }
}
