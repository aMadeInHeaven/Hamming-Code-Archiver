#include <cstdint>
#include <vector>
#include <iostream>

#include "HCoder.h"

void PrintBits(const std::vector<uint8_t> vec) {
    for (int i = 0; i < vec.size(); ++i) {
        for (int j = 7; j >= 0; --j) {
            std::cout << ((vec[i] >> j) & 1);
        }
    }
    std::cout << std::endl;
}

bool HammingCoder::GetDataBit(const std::vector<uint8_t>& data, size_t position) {
    return (data[position / 8] >> (7 - position % 8)) & 1;
}

int HammingCoder::ComputeParityBits(int data_bits) {
    int parity_bits = 0;

    while ((1 << parity_bits) < (data_bits + 1 + parity_bits)) {
        ++parity_bits;
    }

    return parity_bits;
}

void HammingCoder::SetBit(std::vector<uint8_t>& v, size_t index, int value) {
    size_t byte = index / 8;
    size_t bit = index % 8;

    if (value) {
        v[byte] |= (1 << (7 - bit));
    } else {
        v[byte] &= ~(1 << (7 - bit));
    }
}

bool HammingCoder::GetBit(const std::vector<uint8_t>& v, size_t index) {
    return (v[index/8] >> (7 - index % 8)) & 1;
}

uint32_t HammingCoder::GetEncodedSize(const uint32_t data_bytes) {
    size_t data_bits = data_bytes * 8;
    size_t parity_bits = ComputeParityBits(data_bits);
    size_t total_bits = data_bits + parity_bits + 1;
    size_t total_bytes = (total_bits + 7) / 8;

    return total_bytes;
}

std::vector<uint8_t> HammingCoder::Encode(const std::vector<uint8_t>& data) {
    size_t data_bits = data.size() * 8;
    size_t parity_bits = ComputeParityBits(data_bits);
    size_t total_bits = data_bits + parity_bits + 1;
    size_t total_bytes = (total_bits + 7) / 8;

    std::vector<uint8_t> encoded(total_bytes, 0);

    size_t data_index = 0;
    for (size_t enc_index = 1; enc_index < total_bits; ++enc_index) {
        if ((enc_index & (enc_index - 1)) == 0) continue;
        SetBit(encoded, enc_index, GetBit(data, data_index));
        ++data_index;
    }

    size_t parity_index = 0;
    bool parity_val = 0;

    for (size_t par = 0; par < parity_bits; ++par) {
        parity_index = (1 << par);
        parity_val = 0;
        for (size_t bit = 1; bit < total_bits; ++bit) {
            if (bit & parity_index) {
                parity_val ^= GetBit(encoded, bit);
            }
        }
        SetBit(encoded, parity_index, parity_val);
    }

    bool whole_parity = 0;
    for (size_t bit = 1; bit < total_bits; ++bit) {
        whole_parity ^= GetBit(encoded, bit);
    }
    SetBit(encoded, 0, whole_parity);

    return encoded;
}

std::vector<uint8_t> HammingCoder::Decode(const std::vector<uint8_t>& encoded, const size_t data_b) {
    size_t data_bits = data_b * 8;
    size_t parity_bits = ComputeParityBits(data_bits);
    size_t total_bits = data_bits + parity_bits + 1;

    std::vector<uint8_t> processing = encoded;

    size_t error_ind = 0;
    size_t parity_pos = 0;
    bool expected_val = 0;

    for (size_t par_bit = 0; par_bit < parity_bits; ++par_bit) {
        parity_pos = (1 << par_bit);
        expected_val = 0;
        for (size_t bit = 1; bit < total_bits; ++bit) {
            if (bit & parity_pos) {
                expected_val ^= GetBit(processing, bit);
            }
        }
        if (expected_val) {
            error_ind |= parity_pos;
        }
    }

    bool whole_parity = 0;
    for (size_t bit = 1; bit < total_bits; ++bit) {
        whole_parity ^= GetBit(processing, bit);
    }

    bool whole_parity_dif = (GetBit(processing, 0) != whole_parity);
    // std::cout << "\nERROR INDEX = " << error_ind << '\n';

    if (error_ind == 0) {
        if (whole_parity_dif) {
            //std::cout << "Single error in overall parity bit (data is correct)\n";
        } else {
            //std::cout << "No errors detected\n";
        }
    } else if (whole_parity_dif) {
        if (error_ind < total_bits) {
            SetBit(processing, error_ind, !GetBit(processing, error_ind));
            //std::cout << "Single error corrected at position " << error_ind << "\n";
        } else {
            //std::cout << "Error position out of bounds!\n";
        }
    } else {
        //std::cout << "Double error detected (CANNOT CORRECT!)\n";
    }

    std::vector<uint8_t> data(data_b, 0);
    size_t data_index = 0;
    for (size_t pos = 1; pos < total_bits; ++pos) {
        if ((pos & (pos - 1)) == 0) continue;

        if (data_index < data_bits) {
            SetBit(data, data_index, GetBit(processing, pos));
            ++data_index;
        }
    }

    return data;
}