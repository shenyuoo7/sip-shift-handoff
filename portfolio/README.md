# Shift handover journal replay

This C++17 CLI reconstructs outstanding handover items from an ordered TSV
adapter journal. It emits pending transfers and callback tasks, suppresses
adjacent repeat state deliveries for an item, and rejects contradictory states,
identity changes and partial lines. The input file stays with the operator and
can be re-read by a fresh process.

    g++ -std=c++17 -Wall -Wextra -Werror handover.cpp -o handover
    python3 test.py
    ./handover shift.tsv

Every line ends in a newline and contains three tab-separated fields: a stable
handover ID, an action, and the original party's URI-only SIP address. An
adapter would allocate a distinct ID for each transfer attempt, associate
missed call items with the upstream call-log ID, and retain the same peer on
follow-up actions. Start with `transfer_started` or `missed`. Transfers accept
`transfer_connected` or `transfer_failed`; missed or failed items accept
`callback_connected` when a correlated callback connects. Store only synthetic
addresses in shared test data.

Upstream anchors are `Linphone/model/call/CallModel.cpp` (transfer request and
transfer state signal) and `Linphone/model/core/CoreModel.cpp` (call-log updates
and missed call status). The journal schema is local to this tool. The test
starts new processes using synthetic journals. The Qt callback adapter, live
SIP server integration, and journal write ordering in the client remain to be
verified.
