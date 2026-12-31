#pragma once

#include "NotCopyable.h"

class Resource : public NotCopyable {

public:
    Resource() = default;
    Resource(Resource&& original) = default;
};