#include <renderer/engine.hpp>
#include <html/parser.hpp>
#include <css/parser.hpp>
#include <layout/node.hpp>
#include <layout/box.hpp>
#include <filesystem>
#include <iostream>
#include <fstream>

int main(int argc, char *argv[])
{
    if ((argc < 2) || (!std::filesystem::exists(argv[1])))
        return 0;

    std::ifstream ifs(argv[1]);
    std::string content((std::istreambuf_iterator<char>(ifs)),
        (std::istreambuf_iterator<char>()));

    Renderer::Engine engine(content);
    engine.run();
    return 0;
}
