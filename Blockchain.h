#include <cstdint>
#include <vector>
#include "Block.h"

class Blockchain
{
    public:
        Blockchain();

        void add_block(Block new_block);

    private:
        uint32_t _difficulty;
        std::vector<Block> _chain;

        Block get_last_block() const;
};