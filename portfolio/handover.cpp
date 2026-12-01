#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

struct Handover {
    std::string peer;
    std::string last_event;
};

bool accept(Handover& record, const std::string& event, const std::string& peer) {
    if (record.last_event.empty()) {
        if (event != "missed" && event != "transfer_started") {
            return false;
        }
        record = {peer, event};
        return true;
    }
    if (peer != record.peer) {
        return false;
    }
    if (event == record.last_event) {
        return true;
    }
    if ((record.last_event == "transfer_started" &&
         (event == "transfer_connected" || event == "transfer_failed")) ||
        ((record.last_event == "missed" || record.last_event == "transfer_failed") &&
         event == "callback_connected")) {
        record.last_event = event;
        return true;
    }
    return false;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: handover JOURNAL.tsv\n";
        return 2;
    }
    std::ifstream journal(argv[1], std::ios::binary);
    if (!journal) {
        std::cerr << "cannot open journal\n";
        return 2;
    }
    std::map<std::string, Handover> records;
    std::string row;
    unsigned line = 0;
    while (std::getline(journal, row)) {
        ++line;
        if (!row.empty() && row.back() == '\r') {
            row.pop_back();
        }
        const auto first = row.find('\t');
        const auto second = first == std::string::npos ? first : row.find('\t', first + 1);
        if (journal.eof() || first == std::string::npos || first == 0 ||
            second == std::string::npos || row.find('\t', second + 1) != std::string::npos ||
            std::any_of(row.begin(), row.end(), [](unsigned char c) {
                return c < 32 && c != '\t';
            })) {
            std::cerr << "invalid journal record on line " << line << '\n';
            return 2;
        }
        const auto peer = row.substr(second + 1);
        const auto scheme = peer.find(':');
        if ((peer.rfind("sip:", 0) != 0 && peer.rfind("sips:", 0) != 0) ||
            scheme + 1 == peer.size() || peer.find(' ') != std::string::npos ||
            !accept(records[row.substr(0, first)], row.substr(first + 1, second - first - 1), peer)) {
            std::cerr << "invalid state or peer on line " << line << '\n';
            return 2;
        }
    }
    if (journal.bad()) {
        std::cerr << "cannot read journal\n";
        return 2;
    }
    std::cout << "handover_id\tstatus\tpeer\n";
    for (const auto& [id, record] : records) {
        if (record.last_event == "transfer_started") {
            std::cout << id << "\ttransfer_pending\t" << record.peer << '\n';
        } else if (record.last_event == "missed" || record.last_event == "transfer_failed") {
            std::cout << id << "\tcallback_required\t" << record.peer << '\n';
        }
    }
}
