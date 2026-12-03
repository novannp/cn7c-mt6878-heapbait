/*
 * SECURITY-SET-ALLINONE-SIGNATURE @ 0x40008654 (stock DA2 Ghidra / HEAPBAIT_T5 §4.3)
 *
 * Belum ada export Ghidra terpisah di repo; ini rekonstruksi dari pola handler
 * `source_file` + `read_host_file` (bandingkan handler_0x40007674.c, handler_0x40007D54.c)
 * dan catatan live CN7c.
 *
 * Register: FUN_4000301C → LAB_40008654 (bukan handler panjang; thunk ke stack frame
 * di build CN7c stock BR — lihat AIO_x19_TRACE.md “thunk”).
 */

#include <stdint.h>

typedef struct mxml_node mxml_node_t;

extern long  FUN_40011D38(long, long, void *);   /* parse CMD XML → tree root */
extern void *FUN_40013CF0(mxml_node_t *, const char *); /* GET_NODE path */
extern long  FUN_40013694(void *);               /* type-2 → C string @ +0x30 */
extern int   FUN_40035BF0(void *, long, long *, unsigned *, char *); /* read_host_file */
extern void  FUN_40035FCC(long);                 /* free download buf */
extern void  FUN_400136CC(mxml_node_t *);        /* mxmlDelete (live ≈ 0x400136F8) */
extern int   FUN_400388AC(/* AIO setter — stores buf, secondary parse */);

/*
 * Variabel prolog (Arm64) — HEAPBAIT / UART:
 *   x19  = tree root dari FUN_40011D38 (BUKAN spray @ 0x40328070)
 *   x20  = host IO context (param_1)
 *   x21  = path string ("ovf.bin" atau panjang dari XML)
 */
int HANDLER_40008654(long host_io, long cmd_xml)
{
    long tree;          /* lVar3 / x19 */
    int *arg_node;
    long path;
    long buf;           /* sp+0x10 */
    unsigned len;       /* sp+0xc */
    int ret;

    if (host_io == 0 || cmd_xml == 0)
        return (int)0xC0030007; /* invalid param */

    tree = FUN_40011D38(0, cmd_xml, (void *)0x40013B9C);
    if (tree == 0)
        return (int)0xC0020001; /* required node */

    arg_node = (int *)FUN_40013CF0((mxml_node_t *)tree, "source_file");
    if (arg_node == 0 || *arg_node != 2)
        return (int)0xC0020001;

    path = FUN_40013694(arg_node);
    if (path == 0)
        return (int)0xC0020001;

    buf = 0;
    len = 0;
    ret = FUN_40035BF0((void *)host_io, path, &buf, &len, "ovf.bin");
    if (ret < 0) {
        /* UART CN7c: "Read host file failed: ovf.bin" */
        FUN_40035FCC(buf);           /* free(buf) dulu — §4.3 */
        FUN_400136CC((mxml_node_t *)tree);  /* mxmlDelete(tree) — x19 */
        return ret;
    }

    FUN_400388AC(/* buf, len, tree fragments — setter @ 0x40096520 */);
    FUN_400136CC((mxml_node_t *)tree); /* atau tree kedua dari setter; stok beda cabang */
    FUN_40035FCC(buf);
    return 0;
}

/*
 * Urutan teardown handler lain (untuk merge freelist):
 *
 * HANDLER_40007674 read fail @ LAB_4000784c:
 *   FUN_400136CC(tree); lalu FUN_40035FCC(buf);  ← delete SEBELUM free
 *
 * HANDLER_40007D54 error path:
 *   log fail → LAB_40007f08: FUN_40035FCC(buf); FUN_400136CC(tree);
 *
 * AIO §4.3: free(buf) lalu mxmlDelete(tree) pada error.
 * Implikasi T5: saat probe memicu fail path, urutan free/delete bisa beda
 * dari full XX abort; tetap tidak menjadikan buf+0x50 = argumen mxmlDelete.
 */