/*
 * Cleaned C reconstruction of two DA2 functions used by the CN7c T5 path.
 *
 * Source decompilation:
 *   - FUN_400136cc @ 0x400136CC  -> mxmlDelete
 *   - FUN_40002da8 @ 0x40002DA8  -> reg_func1
 *
 * IMPORTANT:
 *   - Addresses/constants are kept exactly as they appeared in the
 *     decompilation and call sites.
 *   - This is a readability cleanup, not a behavioural rewrite.
 *   - The decompilation is from the stock DA2 image. Some live DA2 functions
 *     are shifted (for example live mxmlDelete is at 0x400136F8, +0x2C).
 *     Do not mix stock addresses with live addresses without checking.
 */

#include <stdint.h>
#include <stddef.h>

/* ------------------------------------------------------------------------- */
/* mxmlDelete @ 0x400136CC                                                   */
/* ------------------------------------------------------------------------- */

/*
 * Partial mxml node layout.
 *
 * FACT: these offsets are read/written by the decompiled code.
 * INFERENCE: the semantic field names are inferred from how mxmlDelete uses
 * them; the numeric offsets are the authoritative part.
 */
typedef struct mxml_node {
    uint32_t type;                  /* +0x00 : not touched by mxmlDelete */
    uint32_t reserved_04;           /* +0x04 */
    struct mxml_node *next;         /* +0x08 */
    struct mxml_node *prev;         /* +0x10 */
    struct mxml_node *parent;       /* +0x18 */
    struct mxml_node *first_child;  /* +0x20 */
    struct mxml_node *last_child;   /* +0x28 */
    uint8_t opaque_30[0x28];        /* +0x30..+0x57; type-5 fields live here */
} mxml_node_t;

/*
 * Ghidra name: FUN_40013774.
 * The decompiler printed the first call without arguments; the disassembly
 * shows x0 = current node at that call.  The name/signature is inferred.
 */
extern void mxmlDestroyNode(mxml_node_t *node);

void mxmlDelete(mxml_node_t *node)
{
    mxml_node_t *parent;
    mxml_node_t *next;
    mxml_node_t *prev;
    mxml_node_t *current;
    mxml_node_t *walk;

    /* 0x400136F8 (live) / 0x40013718 (stock): null guard. */
    if (node == NULL) {
        return;
    }

    /*
     * Detach this node from its parent/sibling list.
     * Offsets are exactly those used by the decompilation:
     *   parent      = node + 0x18
     *   next        = node + 0x08
     *   prev        = node + 0x10
     *   parent->child      = parent + 0x20
     *   parent->last_child = parent + 0x28
     */
    parent = node->parent;
    if (parent != NULL) {
        next = node->next;
        prev = node->prev;

        if (prev == NULL) {
            parent->first_child = next;
        } else {
            prev->next = next;
            next = node->next;      /* Ghidra reloaded the same field here. */
        }

        if (next != NULL) {
            next->prev = prev;
        } else {
            parent->last_child = prev;
        }

        node->prev = NULL;
        node->parent = NULL;
        node->next = NULL;
    }

    /*
     * Walk the child chain.  This mirrors the decompiled nested loop:
     *   - descend through first_child while it is non-null;
     *   - clear first_child of each visited node;
     *   - after reaching a leaf, continue with next, or with parent when
     *     next is null and parent is not the node being deleted;
     *   - destroy each visited node with FUN_40013774.
     */
    walk = node->first_child;
    while (walk != NULL) {
        current = walk;

        while ((walk = current->first_child) != NULL) {
            current->first_child = NULL;
            current = walk;

            /* Present in the decompiled control flow; normally unreachable
             * because the loop condition just proved walk != NULL. */
            if (walk == NULL) {
                goto done;
            }
        }

        walk = current->next;
        if (current->next == NULL) {
            walk = NULL;
            if (current->parent != node) {
                walk = current->parent;
            }
        }

        mxmlDestroyNode(current);   /* FUN_40013774 @ 0x40013774 */
    }

done:
    mxmlDestroyNode(node);          /* FUN_40013774(param_1) */
}

/* ------------------------------------------------------------------------- */
/* reg_func1 @ 0x40002DA8                                                    */
/* ------------------------------------------------------------------------- */

/*
 * Call-site signature only.  The decompilation does not prove the return
 * type or the exact handler prototype; only that three values are passed.
 */
typedef void (*da_cmd_handler_t)(void);

extern void da_register_command(const char *command_name,
                                const char *command_group,
                                da_cmd_handler_t handler); /* FUN_4000bb04 */

/* Command-name strings.  Addresses are from the decompilation. */
#define CMD_WRITE_EFUSE              ((const char *)(uintptr_t)0x40054928u)
#define CMD_READ_EFUSE               ((const char *)(uintptr_t)0x40054938u)
#define CMD_GET_HW_INFO              ((const char *)(uintptr_t)0x40054947u)
#define CMD_READ_PARTITION_TABLE     ((const char *)(uintptr_t)0x40054957u)
#define CMD_UNKNOWN_40054970         ((const char *)(uintptr_t)0x40054970u)
#define CMD_EMMC_CONTROL             ((const char *)(uintptr_t)0x4005497Eu)
#define CMD_REBOOT                   ((const char *)(uintptr_t)0x4005498Fu)
#define CMD_WRITE_PARTITION          ((const char *)(uintptr_t)0x4005499Au)
#define CMD_WRITE_FLASH              ((const char *)(uintptr_t)0x400549AEu)
#define CMD_READ_PARTITION           ((const char *)(uintptr_t)0x400549BEu)
#define CMD_READ_FLASH               ((const char *)(uintptr_t)0x400549D1u)
#define CMD_FLASH_ALL                ((const char *)(uintptr_t)0x400549E0u)
#define CMD_ERASE_PARTITION          ((const char *)(uintptr_t)0x400549EEu)
#define CMD_ERASE_FLASH              ((const char *)(uintptr_t)0x40054A02u)
#define CMD_FLASH_UPDATE             ((const char *)(uintptr_t)0x40054A12u)
#define CMD_WRITE_PARTITIONS         ((const char *)(uintptr_t)0x40054A23u)
#define CMD_SET_BOOT_MODE            ((const char *)(uintptr_t)0x40054A38u)
#define CMD_WRITE_PRIVATE_CERT       ((const char *)(uintptr_t)0x40054A4Au)
#define CMD_GET_DA_INFO              ((const char *)(uintptr_t)0x40054A61u)
#define CMD_SET_HOST_INFO            ((const char *)(uintptr_t)0x40054A71u)
#define CMD_HOST_SUPPORTED_COMMANDS  ((const char *)(uintptr_t)0x40054A83u)
#define CMD_GET_DOWNLOADED_IMAGE_FEEDBAC \
                                     ((const char *)(uintptr_t)0x40054A9Fu)

/* Group strings.  Their contents were not resolved by the decompilation. */
#define GROUP_DEFAULT                ((const char *)(uintptr_t)0x40065C2Du)
#define GROUP_ALT                    ((const char *)(uintptr_t)0x4005D51Au)

/* Handler entry points.  LAB_ names are code labels, not declared functions. */
#define HANDLER_WRITE_EFUSE          ((da_cmd_handler_t)(uintptr_t)0x40007674u)
#define HANDLER_READ_EFUSE           ((da_cmd_handler_t)(uintptr_t)0x40007898u)
#define HANDLER_GET_HW_INFO          ((da_cmd_handler_t)(uintptr_t)0x40007F18u)
#define HANDLER_READ_PARTITION_TABLE ((da_cmd_handler_t)(uintptr_t)0x40004F48u)
#define HANDLER_UNKNOWN_40008B00     ((da_cmd_handler_t)(uintptr_t)0x40008B00u)
#define HANDLER_EMMC_CONTROL         ((da_cmd_handler_t)(uintptr_t)0x40008438u)
#define HANDLER_REBOOT               ((da_cmd_handler_t)(uintptr_t)0x40007A50u)
#define HANDLER_WRITE_PARTITION      ((da_cmd_handler_t)(uintptr_t)0x4000367Cu)
#define HANDLER_WRITE_FLASH          ((da_cmd_handler_t)(uintptr_t)0x40004600u)
#define HANDLER_READ_PARTITION       ((da_cmd_handler_t)(uintptr_t)0x40004AB0u)
#define HANDLER_READ_FLASH           ((da_cmd_handler_t)(uintptr_t)0x40004C80u)
#define HANDLER_FLASH_ALL            ((da_cmd_handler_t)(uintptr_t)0x40005910u)
#define HANDLER_ERASE_PARTITION      ((da_cmd_handler_t)(uintptr_t)0x400051B4u)
#define HANDLER_ERASE_FLASH          ((da_cmd_handler_t)(uintptr_t)0x40005414u)
#define HANDLER_FLASH_UPDATE         ((da_cmd_handler_t)(uintptr_t)0x400063E8u)
#define HANDLER_WRITE_PARTITIONS     ((da_cmd_handler_t)(uintptr_t)0x40003C68u)
#define HANDLER_SET_BOOT_MODE        ((da_cmd_handler_t)(uintptr_t)0x40007C28u)
#define HANDLER_WRITE_PRIVATE_CERT   ((da_cmd_handler_t)(uintptr_t)0x40007D54u)
#define HANDLER_GET_DA_INFO          ((da_cmd_handler_t)(uintptr_t)0x40008294u)
#define HANDLER_SET_HOST_INFO        ((da_cmd_handler_t)(uintptr_t)0x40003518u)
#define HANDLER_HOST_SUPPORTED_CMDS  ((da_cmd_handler_t)(uintptr_t)0x400095C8u)
#define HANDLER_GET_DOWNLOADED_FEEDBAC \
                                     ((da_cmd_handler_t)(uintptr_t)0x4000915Cu)

void reg_func1(void)
{
    da_register_command(CMD_WRITE_EFUSE,             GROUP_DEFAULT, HANDLER_WRITE_EFUSE);
    da_register_command(CMD_READ_EFUSE,              GROUP_DEFAULT, HANDLER_READ_EFUSE);
    da_register_command(CMD_GET_HW_INFO,             GROUP_DEFAULT, HANDLER_GET_HW_INFO);
    da_register_command(CMD_READ_PARTITION_TABLE,    GROUP_DEFAULT, HANDLER_READ_PARTITION_TABLE);
    da_register_command(CMD_UNKNOWN_40054970,        GROUP_DEFAULT, HANDLER_UNKNOWN_40008B00);
    da_register_command(CMD_EMMC_CONTROL,            GROUP_DEFAULT, HANDLER_EMMC_CONTROL);
    da_register_command(CMD_REBOOT,                  GROUP_DEFAULT, HANDLER_REBOOT);
    da_register_command(CMD_WRITE_PARTITION,         GROUP_DEFAULT, HANDLER_WRITE_PARTITION);
    da_register_command(CMD_WRITE_FLASH,             GROUP_DEFAULT, HANDLER_WRITE_FLASH);
    da_register_command(CMD_READ_PARTITION,          GROUP_DEFAULT, HANDLER_READ_PARTITION);
    da_register_command(CMD_READ_FLASH,              GROUP_DEFAULT, HANDLER_READ_FLASH);
    da_register_command(CMD_FLASH_ALL,               GROUP_DEFAULT, HANDLER_FLASH_ALL);
    da_register_command(CMD_ERASE_PARTITION,         GROUP_DEFAULT, HANDLER_ERASE_PARTITION);
    da_register_command(CMD_ERASE_FLASH,             GROUP_DEFAULT, HANDLER_ERASE_FLASH);
    da_register_command(CMD_FLASH_UPDATE,            GROUP_DEFAULT, HANDLER_FLASH_UPDATE);
    da_register_command(CMD_WRITE_PARTITIONS,        GROUP_DEFAULT, HANDLER_WRITE_PARTITIONS);
    da_register_command(CMD_FLASH_ALL,               GROUP_ALT,     HANDLER_FLASH_ALL);
    da_register_command(CMD_FLASH_UPDATE,            GROUP_ALT,     HANDLER_FLASH_UPDATE);
    da_register_command(CMD_SET_BOOT_MODE,           GROUP_DEFAULT, HANDLER_SET_BOOT_MODE);
    da_register_command(CMD_WRITE_PRIVATE_CERT,      GROUP_DEFAULT, HANDLER_WRITE_PRIVATE_CERT);
    da_register_command(CMD_GET_DA_INFO,             GROUP_DEFAULT, HANDLER_GET_DA_INFO);
    da_register_command(CMD_SET_HOST_INFO,           GROUP_DEFAULT, HANDLER_SET_HOST_INFO);
    da_register_command(CMD_HOST_SUPPORTED_COMMANDS, GROUP_DEFAULT, HANDLER_HOST_SUPPORTED_CMDS);
    da_register_command(CMD_GET_DOWNLOADED_IMAGE_FEEDBAC,
                                                       GROUP_DEFAULT, HANDLER_GET_DOWNLOADED_FEEDBAC);
}
