extern "C" {
    #include "magidoor/MagiDoor.h"
}
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <string>
#include <cstdio>
#include "FullScreenEditor.h"

int main(int argc, char **argv) {
    char *dropfile = NULL;
    char *msgtmp = NULL;
    char *msginf = NULL;
    bool local = false;
    int socket = -1;

    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0) {
            local = true;
        } else if (strcmp(argv[i], "-d") == 0 && i < argc -1) {
            i++;
            dropfile = argv[i];
        } else if (strcmp(argv[i], "-s") == 0 && i < argc -1) {
            i++;
            socket = strtol(argv[i], NULL, 10);
        } else if (strcmp(argv[i], "-m") == 0 && i < argc -1) {
            i++;
            msgtmp = argv[i];
        } else if (strcmp(argv[i], "-i") == 0 && i < argc -1) {
            i++;
            msginf = argv[i];
        }
    }

    if (msgtmp == NULL) {
        fprintf(stderr, "Missing path/filename of MSGTMP!\n");
        exit(-1);
    }

    if (local) {
        md_init("LOCAL", -1);
    } else if (dropfile != NULL) {
        md_init(dropfile, socket);
    } else {
        fprintf(stderr, "Usage: ./stormedit -d /path/to/drop.file -m /path/to/msgtmp [-i /path/to/msginf ] [ -s socket ] [ -l ]\n");
        fprintf(stderr, " -d path and file name to dropfile (door.sys or door32.sys) **REQUIRED IF NOT LOCAL\n");
        fprintf(stderr, " -m path and file name to MSGTMP **REQUIRED\n");
        fprintf(stderr, " -i path and file name to MSGINF **RECOMMENDED\n");
        fprintf(stderr, " -s socket handle **OPTIONAL\n");
        fprintf(stderr, " -l Local Mode **REQUIRED IF NO DROPFILE\n");
        exit(-1);
    }

    std::string str;

    std::vector<std::string> quotelines;

    std::ifstream file(msgtmp);
    if (file.is_open()) {

        while (std::getline(file, str))
        {
            if (str.at(str.size() - 1) == '\r') {
                quotelines.push_back(str.substr(0, str.size() - 1));
            } else {
                quotelines.push_back(str);
            }
        }
    }

    file.close();

    remove(msgtmp);

    std::vector<std::string> msginf_data;


    if (msginf != NULL) {
        std::ifstream mfile(msginf);
        if (mfile.is_open()) {

            while (std::getline(mfile, str))
            {
                if (str.at(str.size() - 1) == '\r') {
                    msginf_data.push_back(str.substr(0, str.size() - 1));
                } else {
                    msginf_data.push_back(str);
                }
            }
        }

        mfile.close();
    }

    FullScreenEditor *fse;

    if (msginf_data.size() >= 3) {
        fse = new FullScreenEditor(msginf_data.at(0), msginf_data.at(1), msginf_data.at(2), &quotelines, nullptr);
    } else {
        fse = new FullScreenEditor(std::string(mdcontrol.user_alias), "Someone", "New Message", &quotelines, nullptr);
    }
    std::vector<std::string> msg = fse->edit();

    md_clr_scr();

    if (msg.size() == 0) {
        md_printf("`bright red`Message Aborted!`white`\r\n");
        md_exit(0);
    }

    FILE *fptr = fopen(msgtmp, "wb");
    if (!fptr) {
        md_printf("`bright red`Error opening msgtmp for writing!`white`\r\n");
        md_exit(0);
    }

    for (size_t i = 0; i < msg.size(); i++) {
        fprintf(fptr, "%s\r\n", msg.at(i).c_str());
    }

    fclose(fptr);

    md_printf("`bright green`Message Saved!`white`\r\n");

    md_exit(0);
}
