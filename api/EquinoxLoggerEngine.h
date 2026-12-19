/*-
 * BSD 3-Clause License
 *
 * Copyright (c) 2023, Janusz Wolak
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 */

#pragma once

#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "EquinoxLoggerCommon.h"

namespace equinox {

    namespace detail {
        using LogArgument = std::variant<int, unsigned int, long long, unsigned long long, bool, char, float, double, long double, const char*,
                                         std::string_view, const void*>;

        template <typename>
        inline constexpr bool kUnsupportedLogArgument = false;

        template <typename T>
        LogArgument makeLogArgument(T&& value) {
            using Type = std::decay_t<T>;
            if constexpr (std::is_same_v<Type, bool> || std::is_same_v<Type, char> || std::is_floating_point_v<Type>) {
                return LogArgument{value};
            } else if constexpr (std::is_integral_v<Type> && !std::is_same_v<Type, wchar_t> && !std::is_same_v<Type, char16_t> &&
                                 !std::is_same_v<Type, char32_t>) {
                if constexpr (std::is_signed_v<Type>) {
                    if constexpr (sizeof(Type) <= sizeof(int)) {
                        return static_cast<int>(value);
                    } else {
                        return static_cast<long long>(value);
                    }
                } else {
                    if constexpr (sizeof(Type) <= sizeof(unsigned int)) {
                        return static_cast<unsigned int>(value);
                    } else {
                        return static_cast<unsigned long long>(value);
                    }
                }
            } else if constexpr (std::is_same_v<Type, char*> || std::is_same_v<Type, const char*>) {
                return static_cast<const char*>(value);
            } else if constexpr (std::is_same_v<Type, std::string> || std::is_same_v<Type, std::string_view>) {
                return std::string_view{value};
            } else if constexpr (std::is_same_v<Type, std::nullptr_t>) {
                return static_cast<const void*>(nullptr);
            } else if constexpr (std::is_same_v<Type, void*> || std::is_same_v<Type, const void*> ||
                                 std::is_same_v<Type, volatile void*> || std::is_same_v<Type, const volatile void*>) {
                return const_cast<const void*>(value);
            } else {
                static_assert(kUnsupportedLogArgument<Type>, "Unsupported log argument type");
            }
        }
    }  // namespace detail

    class IEquinoxLoggerEngineImpl;
    class EquinoxLoggerEngineImpl;

    class EQUINOX_API EquinoxLoggerEngine {
       public:
        static EquinoxLoggerEngine& getInstance();

        EquinoxLoggerEngine(EquinoxLoggerEngine&) = delete;
        EquinoxLoggerEngine(EquinoxLoggerEngine&&) = delete;
        void operator=(const EquinoxLoggerEngine&) = delete;
        void operator=(const EquinoxLoggerEngine&&) = delete;
        ~EquinoxLoggerEngine();

        template <typename... Args>
        void log(level::LOG_LEVEL msgLevel, const std::string& msgFormat, Args&&... args) {
            if (!shouldLog(msgLevel)) {
                return;
            }

            try {
                const std::vector<detail::LogArgument> arguments{detail::makeLogArgument(std::forward<Args>(args))...};
                logArguments(msgLevel, msgFormat, arguments);
            } catch (const std::exception& ex) {
                std::cout << "[EquinoxLoggerEngine] Message formatting error: " << ex.what() << std::endl;
            }
        }

        bool setup(equinox::level::LOG_LEVEL logLevel, const std::string& logPrefix, equinox::logs_output::SINK logsOutputSink,
                   const std::string& logFileName = kLogFileName, std::size_t maxLogFileSizeBytes = kDefaultMaxLogFileSizeBytes,
                   std::size_t maxLogFiles = kDefaultMaxLogFiles);
        bool setupFromConfigFile(const std::string& configFilePath);
        void changeLevel(level::LOG_LEVEL logLevel);
        bool changeLogsOutputSink(logs_output::SINK logsOutputSink);
        void flush();

       protected:
        EquinoxLoggerEngine();
        EquinoxLoggerEngine(std::unique_ptr<IEquinoxLoggerEngineImpl> mEquinoxLoggerEngineImpl);

       private:
        bool shouldLog(level::LOG_LEVEL msgLevel) const;
        void logArguments(level::LOG_LEVEL msgLevel, const std::string& msgFormat, const std::vector<detail::LogArgument>& arguments);
        void logFormattedMessage(level::LOG_LEVEL msgLevel, const std::string& formattedMessage);

        std::unique_ptr<IEquinoxLoggerEngineImpl> mEquinoxLoggerEngineImpl_;
        mutable std::mutex mEngineMutex_;
    };

} /*namespace equinox*/
