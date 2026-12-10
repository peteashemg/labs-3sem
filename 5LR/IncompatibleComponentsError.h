#pragma once

#include <stdexcept>

#include <string>

class IncompatibleComponentsError : public std::runtime_error {

public:

    explicit IncompatibleComponentsError(const std::string& message);

};
