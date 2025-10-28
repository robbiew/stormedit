#pragma once

#include <string>
#include <vector>

class FullScreenEditor {
public:
    FullScreenEditor(std::string from, std::string to, std::string subject, std::vector<std::string> *quotelines, std::vector<std::string> *body);
    ~FullScreenEditor();

    std::vector<std::string> edit();

private:
    std::string from;
    std::vector<std::string> *initialbuffer;
    std::string to;
    std::string subject;
    std::vector<std::string> quotelines;

    std::string timestr();
    bool reply;
    void gotoyx(int y, int x);
    std::vector<std::string> do_quote();
};
