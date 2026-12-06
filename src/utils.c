#define FNV_OFFSET_BASIS 14695981039346656037ULL
#define FNV_PRIME 1099511628211ULL

unsigned long long hash_string(const char *str, int len) {
    unsigned long long hash = FNV_OFFSET_BASIS;
    
    const unsigned char *p = (const unsigned char *)str;
    
    int i = 0;
    while (i != len && *p != '\0') {
        unsigned char current = *p;
        hash ^= (unsigned long long)current;
        hash *= FNV_PRIME;

        p++; i++;
    }
    
    return hash;
}