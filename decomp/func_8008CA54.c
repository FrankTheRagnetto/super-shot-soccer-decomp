/* cd_search_file_retry - Looks for a file on the game disc by name and keeps trying, resetting the CD drive every 100 failed tries, until it is found. */

int CdSearchFile_v4(char *, void *);
int CdInit_v4(void);
void CdSetDebug(int);
void cd_mode_data(void);
void cd_search_file_retry(void *fp, char *name)
{
 do { int i = 0; while (1) { if (CdSearchFile_v4(name, fp) != 0) { return; } if ((++i) >= 100) { i = 0; CdInit_v4(); CdSetDebug(0); cd_mode_data(); } } } while (0);
}
