#ifndef ASEE_MOD_H
#define ASEE_MOD_H

#define DEVICE_NAME "asee_mod"
#define ASEE_BUF_DEFAULT_SIZE 16

/* Buffer circulaire partagé entre asee_dev.c et asee_sysfs.c */
extern char *cbuf;
extern int buf_size;   /* taille courante du buffer (exposée via asee_buf_size) */
extern int w_idx;
extern int r_idx;
extern int count;      /* nombre d'octets valides (exposé via asee_buf_count) */

/* Fonctions fournies par asee_sysfs.c, appelées depuis asee_dev.c */
int asee_sysfs_init(void);
void asee_sysfs_exit(void);

#endif