#include "IncompatibleComponentsError.h"

using namespace std;

IncompatibleComponentsError::IncompatibleComponentsError(const string& message)

    : runtime_error(message) {}
