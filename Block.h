#include <cstdint>
#include <ctime>
#include <string>
#include <iostream>

class Block
{
    public:
        std::string prev_hash;

        Block(uint32_t index, const std::string& data);

        std::string get_hash() const;

        void mine_block(uint32_t difficulty);

    private:
        uint32_t _index;
        int64_t _nonce;
        std::string _data;
        std::string _hash;
        time_t _time;

        std::string compute_hash() const;
};