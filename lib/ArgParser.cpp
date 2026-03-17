#include <climits>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <cstdio>
#include <vector>
#include <string>

#include "ArgParser.h"

namespace nargparse {

//======================= FLAG =======================//
Flag::Flag(const char* short_name, const char* long_name, bool* user_var, 
           const char* description, bool default_value) :
        short_name(short_name ? short_name : ""),
        long_name(long_name ? long_name : ""),
        description(description ? description : ""),
        user_var(user_var),
        default_value(default_value) {}

//=================== NamedArgument ===================//
NamedArgument::NamedArgument(const char* short_name, const char* long_name, void* user_var,
                  const char* description, ArgType type, Nargs nargs, 
                  const char* error_message, ValidateF validator) :
        short_name(short_name ? short_name : ""),
        long_name(long_name ? long_name : ""),
        description(description ? description : ""),
        error_message(error_message ? error_message : ""),
        user_var(user_var),
        type(type),
        nargs(nargs),
        validator(validator) {} 

NamedArgument::NamedArgument(const NamedArgument& other) 
    : short_name(other.short_name),
      long_name(other.long_name),
      description(other.description),
      error_message(other.error_message),
      user_var(other.user_var),
      type(other.type),
      nargs(other.nargs),
      validator(other.validator) {
    
    for (void* ptr : other.storage) {
        if (type == ArgType::kInt) {
            int* new_val = new int(*static_cast<int*>(ptr));
            storage.push_back(static_cast<void*>(new_val));
        } else if (type == ArgType::kFloat) {
            float* new_val = new float(*static_cast<float*>(ptr));
            storage.push_back(static_cast<void*>(new_val));
        } else if (type == ArgType::kString) {
            char* str = static_cast<char*>(ptr);
            char* new_str = new char[strlen(str) + 1];
            strcpy(new_str, str);
            storage.push_back(static_cast<void*>(new_str));
        }
    }
}

NamedArgument& NamedArgument::operator=(const NamedArgument& other) {
    if (this != &other) {
        for (void* ptr : storage) {
            if (type == ArgType::kInt) {
                delete static_cast<int*>(ptr);
            } else if (type == ArgType::kFloat) {
                delete static_cast<float*>(ptr);
            } else if (type == ArgType::kString) {
                delete[] static_cast<char*>(ptr);
            }
        }
        storage.clear();

        short_name = other.short_name;
        long_name = other.long_name;
        description = other.description;
        error_message = other.error_message;
        user_var = other.user_var;
        type = other.type;
        nargs = other.nargs;
        validator = other.validator;

        for (void* ptr : other.storage) {
            if (type == ArgType::kInt) {
                int* new_val = new int(*static_cast<int*>(ptr));
                storage.push_back(static_cast<void*>(new_val));
            } else if (type == ArgType::kFloat) {
                float* new_val = new float(*static_cast<float*>(ptr));
                storage.push_back(static_cast<void*>(new_val));
            } else if (type == ArgType::kString) {
                char* str = static_cast<char*>(ptr);
                char* new_str = new char[strlen(str) + 1];
                strcpy(new_str, str);
                storage.push_back(static_cast<void*>(new_str));
            }
        }
    }
    return *this;
}

NamedArgument::~NamedArgument() {
    for (void* ptr : storage) {
        if (type == ArgType::kInt) {
            delete static_cast<int*>(ptr);
        } else if (type == ArgType::kFloat) {
            delete static_cast<float*>(ptr);
        } else if (type == ArgType::kString) {
            delete[] static_cast<char*>(ptr);
        }
    }
}

//================= PositionalArgument =================//
PositionalArgument::PositionalArgument(
                void* user_var, const char* description, ArgType type, 
                Nargs nargs, const char* error_message, ValidateF validator) :
        description(description ? description : ""),
        error_message(error_message ? error_message : ""),
        user_var(user_var),
        type(type),
        nargs(nargs),
        validator(validator) {}

PositionalArgument::PositionalArgument(const PositionalArgument& other)
    : description(other.description),
      error_message(other.error_message),
      user_var(other.user_var),
      type(other.type),
      nargs(other.nargs),
      validator(other.validator) {
    for (void* ptr : other.storage) {
        if (type == ArgType::kInt) {
            int* new_val = new int(*static_cast<int*>(ptr));
            storage.push_back(static_cast<void*>(new_val));
        } else if (type == ArgType::kFloat) {
            float* new_val = new float(*static_cast<float*>(ptr));
            storage.push_back(static_cast<void*>(new_val));
        } else if (type == ArgType::kString) {
            char* str = static_cast<char*>(ptr);
            char* new_str = new char[strlen(str) + 1];
            strcpy(new_str, str);
            storage.push_back(static_cast<void*>(new_str));
        }
    }
}

PositionalArgument& PositionalArgument::operator=(const PositionalArgument& other) {
    if (this != &other) {
        for (void* ptr : storage) {
            if (type == ArgType::kInt) {
                delete static_cast<int*>(ptr);
            } else if (type == ArgType::kFloat) {
                delete static_cast<float*>(ptr);
            } else if (type == ArgType::kString) {
                delete[] static_cast<char*>(ptr);
            }
        }
        storage.clear();

        description = other.description;
        error_message = other.error_message;
        user_var = other.user_var;
        type = other.type;
        nargs = other.nargs;
        validator = other.validator;

        for (void* ptr : other.storage) {
            if (type == ArgType::kInt) {
                int* new_val = new int(*static_cast<int*>(ptr));
                storage.push_back(static_cast<void*>(new_val));
            } else if (type == ArgType::kFloat) {
                float* new_val = new float(*static_cast<float*>(ptr));
                storage.push_back(static_cast<void*>(new_val));
            } else if (type == ArgType::kString) {
                char* str = static_cast<char*>(ptr);
                char* new_str = new char[strlen(str) + 1];
                strcpy(new_str, str);
                storage.push_back(static_cast<void*>(new_str));
            }
        }
    }
    return *this;
}

PositionalArgument::~PositionalArgument() {
    for (void* ptr : storage) {
        if (type == ArgType::kInt) {
            delete static_cast<int*>(ptr);
        } else if (type == ArgType::kFloat) {
            delete static_cast<float*>(ptr);
        } else if (type == ArgType::kString) {
            delete[] static_cast<char*>(ptr);
        }
    }
}

//================= ArgumentParser =================//
ArgumentParser::ArgumentParser(const char* program_name, const size_t capacity) :
        program_(program_name),
        max_arg_len_(capacity) {}


bool ArgumentParser::CheckIfStrIsFlag(const char* str) const {
    return (str && str[0] == '-');
}

Flag* ArgumentParser::FindFlag(const char* argument) {
    for (Flag& flag : flag_mas_) {
        if ((!flag.short_name.empty() && flag.short_name == argument) ||
            (!flag.long_name.empty() && flag.long_name == argument)) {
            return &flag;
        }
    }
    return nullptr;
}

NamedArgument* ArgumentParser::FindNamedArg(const char* argument) {
    for (NamedArgument& named_arg : named_args_mas_) {
        if ((!named_arg.short_name.empty() && named_arg.short_name == argument) ||
            (!named_arg.long_name.empty() && named_arg.long_name == argument)) {
            return &named_arg;
        }
    }
    return nullptr;
}

NamedArgument* ArgumentParser::ProcessEqSign(const char*& eq_sign, const char* current) {
    NamedArgument* named_arg = nullptr;
    eq_sign = strchr(current, '=');
    if (eq_sign) {
        std::string name(current, eq_sign - current);
        named_arg = FindNamedArg(name.c_str());
    } else {
        named_arg = FindNamedArg(current);
    }
    return named_arg;
}

ArgType ArgumentParser::GetType(const char* str) const {
    if (!str || *str == '\0') {
        return ArgType::kString;
    }

    char* end_ptr;
    long long int_val = std::strtoll(str, &end_ptr, 10);
    if (*end_ptr == '\0') {
        if (int_val >= INT_MIN && int_val <= INT_MAX) {
            return ArgType::kInt;
        }
    }
    
    double float_val = std::strtod(str, &end_ptr);
    if (*end_ptr == '\0') {
        if (float_val <= kFloatMax && float_val >= -kFloatMax) {
            return ArgType::kFloat;
        }
    }

    return ArgType::kString;
}

bool ArgumentParser::ProcessArgumentCommon(void* user_var, std::vector<void*>& storage, 
                                          ValidateF validator, ArgType arg_type,
                                          const char* argument) {
    ArgType type = GetType(argument);

    if (arg_type == ArgType::kInt && type != ArgType::kInt) return false;
    if (arg_type == ArgType::kFloat && type == ArgType::kString) return false;

    switch (arg_type) {
        case ArgType::kInt: {
            long long long_val = std::strtoll(argument, nullptr, 10);
            int* value = new int;
            *value = static_cast<int>(long_val);
            if (validator.validate_int && !validator.validate_int(*value)) {
                delete value;
                return false;
            }
            storage.push_back(value);
            if (storage.size() == 1) {
                *static_cast<int*>(user_var) = *value;
            }
            break;
        }
        case ArgType::kFloat: {
            double double_val = std::strtod(argument, nullptr);
            float* value = new float;
            *value = static_cast<float>(double_val);
            if (validator.validate_float && !validator.validate_float(*value)) {
                delete value;
                return false;
            }
            storage.push_back(value);
            if (storage.size() == 1) {
                *static_cast<float*>(user_var) = *value;
            }
            break;
        }
        case ArgType::kString: {
            if (validator.validate_string && !validator.validate_string(argument)) {
                return false;
            }
            char* value = new char[max_arg_len_];
            strncpy(value, argument, max_arg_len_ - 1);
            value[max_arg_len_ - 1] = '\0';
            storage.push_back(value);
            if (storage.size() == 1) {
                strcpy(static_cast<char*>(user_var), value);
            }
            break;
        }
        default: return false;
    }
    return true;
}

bool ArgumentParser::ProcessPosArg(PositionalArgument* pos_arg, const char* argument) {
    if (!argument) return false;
    if (strlen(argument) + 1 > max_arg_len_) {
        return false;
    }
    return ProcessArgumentCommon(pos_arg->user_var, pos_arg->storage, 
                                pos_arg->validator, pos_arg->type, argument);
}

bool ArgumentParser::ProcessNamedArgument(NamedArgument* named_arg, const char* argument) {
    if (!argument) return false;
    if (strlen(argument) + 1 > max_arg_len_) {
        return false;
    }
    return ProcessArgumentCommon(named_arg->user_var, named_arg->storage, 
                                named_arg->validator, named_arg->type, argument);
}

void ArgumentParser::ChangePosIndex(std::size_t& pos_index) {
    if (pos_index < pos_args_mas_.size()) {
        PositionalArgument& pos_arg = pos_args_mas_[pos_index];
        if (!pos_arg.storage.empty()) {
            ++pos_index;
        }
    }
}

void ArgumentParser::ChangePosIndexNargs(Nargs narg, std::size_t& pos_index) {
    switch (narg) {
        case Nargs::kNargsRequired:
        case Nargs::kNargsOptional:
            ++pos_index;
            break;
        case Nargs::kNargsOneOrMore:
        case Nargs::kNargsZeroOrMore:
            break;
    }
}

bool ArgumentParser::CheckNargs(bool is_named, void* arg, Nargs narg) const {
    std::vector<void*>* v = nullptr;
    if (is_named) {
        v = &(static_cast<NamedArgument*>(arg)->storage);
    } else {
        v = &(static_cast<PositionalArgument*>(arg)->storage);
    }
    
    if (narg == Nargs::kNargsRequired && v->size() != 1) {
        return false;
    }
    if (narg == Nargs::kNargsOneOrMore && v->size() == 0) {
        return false;
    }
    if (narg == Nargs::kNargsOptional && v->size() > 1) {
        return false;
    }
    return true;
}


bool ArgumentParser::ValidateRequired() const {
    for (const PositionalArgument& pos_arg : pos_args_mas_) {
        if (!CheckNargs(false, const_cast<void*>(static_cast<const void*>(&pos_arg)), pos_arg.nargs)) 
            return false;
    }
    for (const NamedArgument& named_arg : named_args_mas_) {
        if (!CheckNargs(true, const_cast<void*>(static_cast<const void*>(&named_arg)), named_arg.nargs)) 
            return false;
    }
    return true;
}

// Public methods
bool ArgumentParser::Parse(std::size_t len, const char** argv) {
    if (!argv || len == 0) {
        return false;
    }
    
    const char* eq_sign = nullptr;
    const char* value = nullptr;

    NamedArgument* named_arg = nullptr;
    Flag* flag = nullptr;

    bool* done = new bool[len];
    for (std::size_t i = 0; i < len; ++i) {
        done[i] = false;
    }
    const char* current = nullptr;

    PositionalArgument* pos_arg = pos_args_mas_.empty() ? nullptr : &pos_args_mas_[0];
    std::size_t pos_index = 0;

    for (std::size_t i = 1; i < len; ++i) {
        current = argv[i];
        if (!done[i] && CheckIfStrIsFlag(current)) {
            flag = FindFlag(current);
            named_arg = ProcessEqSign(eq_sign, current);

            if (flag && named_arg) {
                std::cerr << "Flag and NamedArg with same --flag\n";
                delete[] done;
                return false;
            }

            if (flag) {
                *(flag->user_var) = true;
                done[i] = true;
                ChangePosIndex(pos_index);
                continue;
            }
            
            if (named_arg) {
                done[i] = true;
                if (eq_sign) {
                    value = eq_sign + 1;
                } else {
                    if (i + 1 >= len) {
                        std::cerr << "No value for named argument\n";
                        delete[] done;
                        return false;
                    }
                    done[i+1] = true;
                    value = argv[++i];
                }
                
                if(!ProcessNamedArgument(named_arg, value)) {
                    std::cerr << "Process argument fail\n";
                    delete[] done;
                    return false;
                }

                ChangePosIndex(pos_index);
            }
        }
        
        if (done[i]) continue;
        if (pos_index < pos_args_mas_.size()) {
            pos_arg = &pos_args_mas_[pos_index];
            
            if (ProcessPosArg(pos_arg, current)) {
                done[i] = true;
                ChangePosIndexNargs(pos_arg->nargs, pos_index);
            } else {
                ++pos_index;
                i--;
            }
        }
    }

    if (!ValidateRequired()) {
        delete[] done;
        return false;
    }

    for (std::size_t i = 1; i < len; ++i) {
        if (!done[i]) {
            std::cerr << "Some values are not processed\n";
            delete[] done;
            return false;
        }
    }

    delete[] done;

    if (help_flag_) {
        PrintHelp();
    }

    return true;
}

bool ArgumentParser::Parse(std::size_t len, char** argv) {
    return Parse(len, const_cast<const char**>(argv));
}

void ArgumentParser::AddHelp() {
    AddFlag("-h", "--help", &help_flag_, "Show help message", false);
}


void ArgumentParser::AddFlag(const char* short_name, const char* long_name, bool* user_var, 
                            const char* description, bool default_value) {
    *user_var = default_value;
    flag_mas_.emplace_back(short_name, long_name, user_var, description, default_value);
}

void ArgumentParser::AddArgument(const char* short_name, const char* long_name, int* user_var, 
                                const char* description, Nargs ammount, 
                                ValidateInt validate_int, const char* error_msg) {
    ValidateF validator(validate_int);
    named_args_mas_.emplace_back(short_name, long_name, static_cast<void*>(user_var), 
                               description, ArgType::kInt, ammount, error_msg, validator);
}

void ArgumentParser::AddArgument(const char* short_name, const char* long_name, float* user_var, 
                                const char* description, Nargs ammount, 
                                ValidateFloat validate_float, const char* error_msg) {
    ValidateF validator(validate_float);
    named_args_mas_.emplace_back(short_name, long_name, static_cast<void*>(user_var), 
                               description, ArgType::kFloat, ammount, error_msg, validator);
}

void ArgumentParser::AddArgument(const char* short_name, const char* long_name, char (*user_var)[], 
                                const char* description, Nargs ammount, 
                                ValidateString validate_string, const char* error_msg) {
    ValidateF validator(validate_string);
    named_args_mas_.emplace_back(short_name, long_name, static_cast<void*>(user_var), 
                               description, ArgType::kString, ammount, error_msg, validator);
}

void ArgumentParser::AddArgument(int* user_var, const char* description, 
                                Nargs ammount, ValidateInt validate_int, const char* error_msg) {
    ValidateF validator(validate_int);
    pos_args_mas_.emplace_back(static_cast<void*>(user_var), description, 
                             ArgType::kInt, ammount, error_msg, validator);
}

void ArgumentParser::AddArgument(float* user_var, const char* description, 
                                Nargs ammount, ValidateFloat validate_float, const char* error_msg) {
    ValidateF validator(validate_float);
    pos_args_mas_.emplace_back(static_cast<void*>(user_var), description, 
                             ArgType::kFloat, ammount, error_msg, validator);
}

void ArgumentParser::AddArgument(char (*user_var)[], const char* description, 
                                Nargs ammount, ValidateString validate_string, const char* error_msg) {
    ValidateF validator(validate_string);
    pos_args_mas_.emplace_back(static_cast<void*>(user_var), description, 
                             ArgType::kString, ammount, error_msg, validator);
}


std::size_t ArgumentParser::GetRepeatedCount(const char* identifier) const {
    for (const NamedArgument& named_arg : named_args_mas_) {
        if (named_arg.description == identifier) {
            return named_arg.storage.size();
        }
    }

    for (const PositionalArgument& pos_arg : pos_args_mas_) {
        if (pos_arg.description == identifier) {
            return pos_arg.storage.size();
        }
    }

    return 0;
}


bool ArgumentParser::GetRepeated(const char* identifier, std::size_t index, int* user_var) const {
    if (!user_var) return false;
    
    for (const NamedArgument& named_arg : named_args_mas_) {
        if (named_arg.description == identifier && named_arg.type == ArgType::kInt) {
            if (index < named_arg.storage.size()) {
                *user_var = *static_cast<int*>(named_arg.storage[index]);
                return true;
            }
            return false;
        }
    }

    for (const PositionalArgument& pos_arg : pos_args_mas_) {
        if (pos_arg.description == identifier && pos_arg.type == ArgType::kInt) {
            if (index < pos_arg.storage.size()) {
                *user_var = *static_cast<int*>(pos_arg.storage[index]);
                return true;
            }
            return false;
        }
    }

    return false;
}

bool ArgumentParser::GetRepeated(const char* identifier, std::size_t index, float* user_var) const {
    if (!user_var) return false;
    
    for (const NamedArgument& named_arg : named_args_mas_) {
        if (named_arg.description == identifier && named_arg.type == ArgType::kFloat) {
            if (index < named_arg.storage.size()) {
                *user_var = *static_cast<float*>(named_arg.storage[index]);
                return true;
            }
            return false;
        }
    }

    for (const PositionalArgument& pos_arg : pos_args_mas_) {
        if (pos_arg.description == identifier && pos_arg.type == ArgType::kFloat) {
            if (index < pos_arg.storage.size()) {
                *user_var = *static_cast<float*>(pos_arg.storage[index]);
                return true;
            }
            return false;
        }
    }

    return false;
}

bool ArgumentParser::GetRepeated(const char* identifier, std::size_t index, const char** user_var) const {
    if (!user_var) return false;
    
    for (const NamedArgument& named_arg : named_args_mas_) {
        if (named_arg.description == identifier && named_arg.type == ArgType::kString) {
            if (index < named_arg.storage.size()) {
                *user_var = static_cast<char*>(named_arg.storage[index]);
                return true;
            }
            return false;
        }
    }

    for (const PositionalArgument& pos_arg : pos_args_mas_) {
        if (pos_arg.description == identifier && pos_arg.type == ArgType::kString) {
            if (index < pos_arg.storage.size()) {
                *user_var = static_cast<char*>(pos_arg.storage[index]);
                return true;
            }
            return false;
        }
    }

    return false;
}

// Print methods
void ArgumentParser::PrintHelp() const {
    std::cout << "PROGRAM: " << program_ << '\n';
    std::cout << "MAX_ARG_LEN: " << max_arg_len_ << '\n';
    std::cout << "========================================\n\n";
    PrintFlagsInfo();
    PrintNamedInfo();
    PrintPosInfo();
}

void ArgumentParser::PrintFlagsInfo() const {
    std::cout << "\nFLAGS\n";
    printf("%-30s %-30s %-15s\n", "short, long names", "description", "default_val");
    std::cout << "----------------------------------------------------------------------------\n";
    for (const Flag& flag : flag_mas_) {
        if (!flag.short_name.empty() && !flag.long_name.empty()) {
            std::cout << flag.short_name << ", " << flag.long_name;
        } else if (!flag.short_name.empty()) {
            std::cout << flag.short_name;
        } else {
            std::cout << flag.long_name;
        }
        std::cout << "    DESCRIPTION: ";
        std::cout << flag.description << "         DEF_VAL: " << (flag.default_value ? "true" : "false") << '\n';
    }
    std::cout << "\n";
}

void ArgumentParser::PrintNamedInfo() const {
    std::cout << "\nNAMED ARGUMENTS\n";
    printf("%-30s %-25s %-15s %-15s\n", "short, long names", "description", "type", "nargs");
    std::cout << "----------------------------------------------------------------------------------------\n";
    for (const NamedArgument& arg : named_args_mas_) {
        if (!arg.short_name.empty() && !arg.long_name.empty()) {
            std::cout << arg.short_name << ", " << arg.long_name;
        } else if (!arg.short_name.empty()) {
            std::cout << arg.short_name;
        } else {
            std::cout << arg.long_name;
        }
        
        const char* type_str = "unknown";
        switch (arg.type) {
            case ArgType::kInt: type_str = "int"; break;
            case ArgType::kFloat: type_str = "float"; break;
            case ArgType::kString: type_str = "string"; break;
            default: type_str = "unknown"; break;
        }
        std::cout << "    DESCRIPTION: " << arg.description;
        std::cout << "         TYPE: " << type_str;

        const char* nargs_str = "unknown";
        switch (arg.nargs) {
            case Nargs::kNargsRequired: nargs_str = "required"; break;
            case Nargs::kNargsOptional: nargs_str = "optional"; break;
            case Nargs::kNargsZeroOrMore: nargs_str = "zero_or_more"; break;
            case Nargs::kNargsOneOrMore: nargs_str = "one_or_more"; break;
            default: nargs_str = "unknown"; break;
        }
        std::cout << "        NARGS: " << nargs_str << '\n';
    }
}

void ArgumentParser::PrintPosInfo() const {
    std::cout << "\nPOSITIONAL ARGUMENTS\n";
    printf("%-25s %-15s %-15s\n", "description", "type", "nargs");
    std::cout << "----------------------------------------------------------------------------------------\n";
    for (const PositionalArgument& arg : pos_args_mas_) {
        const char* type_str = "unknown";
        switch (arg.type) {
            case ArgType::kInt: type_str = "int"; break;
            case ArgType::kFloat: type_str = "float"; break;
            case ArgType::kString: type_str = "string"; break;
            default: type_str = "unknown"; break;
        }
        std::cout << "DESCRIPTION: " << arg.description;
        std::cout << "         TYPE: " << type_str;

        const char* nargs_str = "unknown";
        switch (arg.nargs) {
            case Nargs::kNargsRequired: nargs_str = "required"; break;
            case Nargs::kNargsOptional: nargs_str = "optional"; break;
            case Nargs::kNargsZeroOrMore: nargs_str = "zero_or_more"; break;
            case Nargs::kNargsOneOrMore: nargs_str = "one_or_more"; break;
            default: nargs_str = "unknown"; break;
        }
        std::cout << "        NARGS: " << nargs_str << '\n';
    }
}

} // namespace nargparse