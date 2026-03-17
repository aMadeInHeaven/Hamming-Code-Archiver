#ifndef _HCODER_H_
#define _HCODER_H_

#include <cstdint>
#include <vector>
#include <cmath>

void PrintBits(const std::vector<uint8_t> vec);

class HammingCoder {
public:
    HammingCoder() = default;
    std::vector<uint8_t> Encode(const std::vector<uint8_t>& data);
    std::vector<uint8_t> Decode(const std::vector<uint8_t>& encoded, const size_t data_b);
    uint32_t GetEncodedSize(const uint32_t data_bytes);

private:

    bool GetDataBit(const std::vector<uint8_t>& data, size_t position);

    int ComputeParityBits(int data_bits);
    void SetBit(std::vector<uint8_t>& v, size_t index, int value);
    bool GetBit(const std::vector<uint8_t>& v, size_t index);

};


#endif