#pragma once

#include <iostream>

namespace log {

    //declayer types of errors;
    enum class Type {
        ldebug,
        lwarn,
        lerror, 
        lfatal
    };

    //remove the need for log::Type::{ERRORTYPE} for log::{ERRORTYPE}
    using enum Type;

    //map Type to strings
    inline std::string get_type_name(const Type& type) {
        switch (type) {
            case Type::ldebug: return "DEBUG";
            case Type::lwarn: return "WARN";
            case Type::lerror: return "ERROR";
            case Type::lfatal: return "FATAL";
            default: return "UNKNOWN"; //return UNKNOWN type if not found
        }
    }

    //general logging function
    template <typename... Args>
    inline void log(const Type& type, const Args&... args) {
        std::cout << "[" << get_type_name(type) << "] : ";
        (std::cout << ... << args) << std::endl;
    }

    //debug log function
    template <typename... Args>
    inline void debug(const Args&... args) {log(Type::ldebug, args...);}

    //warn log function
    template <typename... Args>
    inline void warn(const Args&... args) {log(Type::lwarn, args...);}

    //error log function
    template <typename... Args>
    inline void error(const Args&... args) {log(Type::lerror, args...);}

    //fatal warn function
    template <typename... Args>
    inline void fatal(const Args&... args) {log(Type::lfatal, args...);}

};