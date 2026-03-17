#ifndef ARGPARSER_H
#define ARGPARSER_H

#include <cstdlib>
#include <vector>
#include <string>

namespace nargparse {

const float kFloatMax = 3.40282346638528859812e+38f;
const float kFloatMin = 1.17549435082228750797e-38f;

using ValidateInt = bool (*)(const int&);
using ValidateFloat = bool (*)(const float&);
using ValidateString = bool (*)(const char* const&);

union ValidateF {
    ValidateInt validate_int;
    ValidateFloat validate_float;
    ValidateString validate_string;

    ValidateF() : validate_int(nullptr) {}
    
    ValidateF(ValidateInt val_int) : validate_int(val_int) {}
    ValidateF(ValidateFloat val_float) : validate_float(val_float) {}
    ValidateF(ValidateString val_str) : validate_string(val_str) {}
};

enum class Nargs {
    kNargsOneOrMore,
    kNargsZeroOrMore,
    kNargsRequired,
    kNargsOptional
};

enum class ArgType {
    kInt,
    kFloat,
    kString,
    kWrong
};

struct Flag {
    std::string short_name;
    std::string long_name;
    std::string description;

    bool* user_var;
    bool default_value = false;

    Flag(const char* short_name, const char* long_name, bool* user_var, 
         const char* description, bool default_value = false);
    ~Flag() = default;
};

struct NamedArgument {
    std::string short_name;
    std::string long_name;
    std::string description;
    std::string error_message;

    ArgType type;
    Nargs nargs;
    std::vector<void*> storage;
    ValidateF validator;
    void* user_var;
    
    NamedArgument(const char* short_name, const char* long_name, void* user_var,
                  const char* description, ArgType type, Nargs nargs = Nargs::kNargsOptional, 
                  const char* error_message = nullptr, ValidateF validator = ValidateF());
    NamedArgument(const NamedArgument& other);
    NamedArgument& operator=(const NamedArgument& other);

    ~NamedArgument();
};

struct PositionalArgument {
    std::string description;
    std::string error_message;

    ArgType type;
    Nargs nargs;
    std::vector<void*> storage;
    ValidateF validator;
    void* user_var;
    
    PositionalArgument(void* user_var, const char* description, ArgType type, 
                       Nargs nargs = Nargs::kNargsOptional, const char* error_message = nullptr, 
                       ValidateF validator = ValidateF());
    PositionalArgument(const PositionalArgument& other);
    PositionalArgument& operator=(const PositionalArgument& other);

    ~PositionalArgument();
};

class ArgumentParser {
private:
    std::string program_;
    size_t max_arg_len_;

    std::vector<Flag> flag_mas_;
    std::vector<NamedArgument> named_args_mas_;
    std::vector<PositionalArgument> pos_args_mas_;

    bool help_flag_ = false;

    bool CheckIfStrIsFlag(const char* str) const;
    Flag* FindFlag(const char* argument);
    NamedArgument* FindNamedArg(const char* argument);
    NamedArgument* ProcessEqSign(const char*& eq_sign, const char* current);
    bool ProcessArgumentCommon(void* user_var, std::vector<void*>& storage, 
                              ValidateF validator, ArgType arg_type,
                              const char* argument);
    bool ProcessPosArg(PositionalArgument* pos_arg, const char* argument);
    bool ProcessNamedArgument(NamedArgument* named_arg, const char* argument);
    ArgType GetType(const char* str) const;
    void ChangePosIndex(std::size_t& pos_index);
    void ChangePosIndexNargs(Nargs narg, std::size_t& pos_index);
    bool CheckNargs(bool is_named, void* arg, Nargs narg) const;
    bool ValidateRequired() const;
    
    // Help Functions
    void PrintHelp() const;
    void PrintFlagsInfo() const;
    void PrintNamedInfo() const;
    void PrintPosInfo() const;
public:
    ArgumentParser(const char* program_name, const size_t capacity = 512);
    ~ArgumentParser() = default;

    bool Parse(std::size_t len, const char** argv);
    bool Parse(std::size_t len, char** argv);
    
    // Add help flag
    void AddHelp();
    
    // Add flag methods
    void AddFlag(const char* short_name, const char* long_name, bool* user_var, 
                 const char* description, bool default_value = false);
    
    // Add named argument methods
    void AddArgument(const char* short_name, const char* long_name, int* user_var, 
                     const char* description, Nargs ammount = Nargs::kNargsRequired, 
                     ValidateInt validate_int = nullptr, const char* error_msg = nullptr);
    
    void AddArgument(const char* short_name, const char* long_name, float* user_var, 
                     const char* description, Nargs ammount = Nargs::kNargsRequired, 
                     ValidateFloat validate_float = nullptr, const char* error_msg = nullptr);
    
    void AddArgument(const char* short_name, const char* long_name, char (*user_var)[], 
                     const char* description, Nargs ammount = Nargs::kNargsRequired, 
                     ValidateString validate_string = nullptr, const char* error_msg = nullptr);
    
    // Add positional argument methods
    void AddArgument(int* user_var, const char* description, 
                     Nargs ammount = Nargs::kNargsRequired, 
                     ValidateInt validate_int = nullptr, const char* error_msg = nullptr);
    
    void AddArgument(float* user_var, const char* description, 
                     Nargs ammount = Nargs::kNargsRequired, 
                     ValidateFloat validate_float = nullptr, const char* error_msg = nullptr);
    
    void AddArgument(char (*user_var)[], const char* description, 
                     Nargs ammount = Nargs::kNargsRequired, 
                     ValidateString validate_string = nullptr, const char* error_msg = nullptr);
    
    // Repeated arguments access methods
    std::size_t GetRepeatedCount(const char* identifier) const;
    bool GetRepeated(const char* identifier, std::size_t index, int* user_var) const;
    bool GetRepeated(const char* identifier, std::size_t index, float* user_var) const;
    bool GetRepeated(const char* identifier, std::size_t index, const char** user_var) const;
};

} // namespace nargparse

#endif