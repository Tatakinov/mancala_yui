#ifndef VARIANT_FACTORY_MANCALA_H_
#define VARIANT_FACTORY_MANCALA_H_

#include <memory>
#include <string>

#include "variant.h"

class VariantFactory {
    public:
        static std::shared_ptr<Variant> create(std::string variant_name);
};

#endif // VARIANT_FACTORY_MANCALA_H_
