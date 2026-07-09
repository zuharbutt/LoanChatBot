#pragma once
#include "application_model.h"
#include <string>
#include <vector>

// Checkpoint statuses for partial applications
// C1 = Personal info complete
// C2 = Financial info complete
// C3 = References + images complete
// COMPLETE = Final submission confirmed
enum class CheckpointStatus {
    NONE,
    C1,
    C2,
    C3,
    COMPLETE
};

std::string checkpointStatusToString(CheckpointStatus s);
CheckpointStatus stringToCheckpointStatus(const std::string &s);

class CheckpointManager {
public:
    // Save a checkpoint (partial application) to applications.txt with checkpoint status
    // Returns true on success
    static bool saveCheckpoint(const Application &app, const std::string &appId, CheckpointStatus status);

    // Load an application by appID and CNIC (verify ownership)
    // Returns true if found and CNIC matches, fills app and outStatus
    static bool loadCheckpoint(const std::string &appId, const std::string &cnic, Application &app, CheckpointStatus &outStatus);

    // List all checkpoint appIDs for a given CNIC (for user to pick which to resume)
    static std::vector<std::string> listCheckpointsByContact(const std::string &cnic);

    // Check if an appID exists (for validation)
    static bool appIdExists(const std::string &appId);
};
