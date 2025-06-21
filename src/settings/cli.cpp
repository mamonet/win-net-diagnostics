// src/settings/cli.cpp
#include <iostream>
#include <string>

#include <boost/program_options.hpp>

#include "settings.h"

namespace poller {

// Parse argv for -c <ini>. Returns the config path (default poller.ini) and
// sets show_help so main can print usage and exit.
std::string parse_cli(int argc, char** argv, bool& show_help) {
    namespace po = boost::program_options;

    std::string config = "poller.ini";
    po::options_description desc("device-poller options");
    desc.add_options()("help,h", "show this help")(
        "config,c",
        po::value<std::string>(&config)->default_value("poller.ini"),
        "path to poller.ini");

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, desc), vm);
    po::notify(vm);

    show_help = vm.count("help") > 0;
    if (show_help) {
        std::cout << desc << std::endl;
    }
    return config;
}

}  // namespace poller
