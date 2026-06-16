#include <vector>
#include "Blockchain.h"

Blockchain::Blockchain()
{
    _chain.push_back(Block(0, "Genesis Block"));
    _difficulty = 5;
}

void Blockchain::add_block(Block new_block)
{
    new_block.prev_hash = get_last_block().get_hash();
    new_block.mine_block(_difficulty);
    _chain.push_back(new_block);
}

Block Blockchain::get_last_block() const
{
    return _chain.back();
}