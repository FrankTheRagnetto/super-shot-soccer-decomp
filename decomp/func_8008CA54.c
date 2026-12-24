/* cd_search_file_retry - Looks for a file on the game disc by name and keeps trying, resetting the CD drive every 100 failed tries, until it is found. */

int CdSearchFile_v4(char *, void *);
int CdInit_v4(void);
void func_800A4DE8(int);
void func_8008CC54(void);
void func_8008CA54(void *fp, char *name)
{
 do { int i = 0; while (1) { if (CdSearchFile_v4(name, fp) != 0) { return; } if ((++i) >= 100) { i = 0; CdInit_v4(); func_800A4DE8(0); func_8008CC54(); } } } while (0);
}
