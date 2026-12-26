// A security descriptor built step by step: Everyone may read the file, nobody else is mentioned.
#include "../../common-win.h"

int main(void) {
    // --8<-- [start:acl]
    SECURITY_DESCRIPTOR sd;
    SID_IDENTIFIER_AUTHORITY world = SECURITY_WORLD_SID_AUTHORITY;
    PSID everyone;
    DWORD room[64]; // memory for the ACL, aligned to 4 bytes
    PACL acl = (PACL)room;

    if (!AllocateAndInitializeSid(&world, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &everyone)) {
        die("AllocateAndInitializeSid"); // S-1-1-0
    }
    if (!InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION) ||
        !InitializeAcl(acl, sizeof room, ACL_REVISION) ||
        // The order of the entries matters: the first one that decides wins, so denials go first.
        !AddAccessDeniedAce(acl, ACL_REVISION, FILE_WRITE_DATA, everyone) ||
        !AddAccessAllowedAce(acl, ACL_REVISION, GENERIC_READ | DELETE, everyone) ||
        !SetSecurityDescriptorDacl(&sd, TRUE, acl, FALSE)) {
        die("security descriptor");
    }
    SECURITY_ATTRIBUTES sa = {.nLength = sizeof sa, .lpSecurityDescriptor = &sd};
    HANDLE f =
        CreateFileA("so-acl.txt", GENERIC_READ, 0, &sa, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        die("CreateFile");
    }
    CloseHandle(f);
    f = CreateFileA("so-acl.txt", GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    printf("opening to write: %s\n", f == INVALID_HANDLE_VALUE ? "denied" : "allowed");
    // --8<-- [end:acl]
    expect(f == INVALID_HANDLE_VALUE, "write denied");
    DeleteFileA("so-acl.txt");
    FreeSid(everyone);
}
