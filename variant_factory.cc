#include "variant_factory.h"

#include "variant_kalah.h"
#include "variant_null.h"

std::shared_ptr<Variant> VariantFactory::create(std::string variant_name) {
    if (variant_name == "Kalah") {
        return std::make_shared<VariantKalah>();
    }
    else {
        return std::make_shared<VariantNull>();
    }
}
