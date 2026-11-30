#include "block.h"
#include "rfc8032_example.h"
#include <stdio.h>

int main(void)
{
    const int ok = ed25519_verify(example_public, example_signature,
                                  sizeof example_signature, NULL, 0);
    const unsigned char changed[] = "changed";
    const int bad = ed25519_verify(example_public, example_signature,
                                   sizeof example_signature, changed, sizeof changed - 1);
    if (ok != 1 || bad != 0)
        return 1;
    puts("RFC 8032 signature: valid");
    puts("Changed message: rejected");
    return 0;
}
