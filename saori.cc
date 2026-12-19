#include "saori.h"

#include <iostream>
#include <optional>
#include <sstream>

#include "request.h"
#include "response.h"
#include "mancala.h"

Mancala mancala;

bool __load(std::string path) {
    return true;
}

bool __unload() {
    return true;
}

std::string __request(std::string request) {
    Base::Request req = Base::Request::parse(request);
    if (req.getCommand() == "GET Version") {
        Base::Response res{204, "No Content", "SAORI/1.0"};
        return res;
    }
    if ( ! req["Argument0"]) {
        Base::Response res{400, "Bad Request", "SAORI/1.0"};
        return res;
    }
    std::string command = req["Argument0"].value();
    if (command == "variant") {
        if ( ! req["Argument1"]) {
            Base::Response res{400, "Bad Request", "SAORI/1.0"};
            return res;
        }
        mancala.setVariant(req["Argument1"].value());
    }
    if (command == "position") {
        if ( ! req["Argument1"]) {
            Base::Response res{400, "Bad Request", "SAORI/1.0"};
            return res;
        }
        mancala.setPosition(req["Argument1"].value());
    }
    if (command == "search") {
        if ( ! req["Argument1"]) {
            Base::Response res{400, "Bad Request", "SAORI/1.0"};
            return res;
        }
        std::istringstream iss(req["Argument1"].value());
        int depth   = 1;
        iss >> depth;
        score_t value;
        for (int i = 1; i <= depth; i++) {
            value = mancala.search(depth);
        }
        Base::Response res{200, "OK", "SAORI/1.0"};
        res.set("Result", (value & 0x0f) + 1);
        res.set("Value0", value >> 16);
        return res;
    }
invalid:
    Base::Response res{204, "No Content", "SAORI/1.0"};
    return res;
}
