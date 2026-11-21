#ifndef _KERNEL_ARCH_X86_64_LIMINE_HH
#define _KERNEL_ARCH_X86_64_LIMINE_HH

#if defined(__cplusplus) && !defined(__ASM__)
extern "C" {
#endif

#ifndef __ASM__
#  ifdef LIMINE_NO_POINTERS
#    define LIMINE_PTR(TYPE) u64
#  else
#    define LIMINE_PTR(TYPE) TYPE
#  endif
#endif /* __ASM__ */

#define LIMINE_REQUESTS_START_MARKER                                           \
  0xf6b8f4b39de7d1ae, 0xfab91a6940fcb9cf, 0x785c6ed015d3e316, 0x181e920a7852b9d9

#define LIMINE_REQUESTS_END_MARKER 0xadc0e0531bb10d03, 0x9572709f31764c62

#define LIMINE_BASE_REVISION(N) 0xf9562b2d5c95a6c8, 0x6a7b384944536bdc, (N)

#ifndef __ASM__
#  define LIMINE_BASE_REVISION_SUPPORTED(VAR) ((VAR)[2] == 0)
#  define LIMINE_LOADED_BASE_REVISION_VALID(VAR)                               \
    ((VAR)[1] != 0x6a7b384944536bdc)
#  define LIMINE_LOADED_BASE_REVISION(VAR) ((VAR)[1])
#endif /* __ASM__ */

#define LIMINE_COMMON_MAGIC 0xc7b1dd30df4c8b88, 0x0a82e883a194f07b

#ifndef __ASM__
  struct limine_uuid {
    u32 a;
    u16 b;
    u16 c;
    u8 d[8];
  };
#else
#  define LIMINE_UUID_A_OFFSET 0x0
#  define LIMINE_UUID_B_OFFSET 0x4
#  define LIMINE_UUID_C_OFFSET 0x6
#  define LIMINE_UUID_D_OFFSET 0x8
#  define LIMINE_UUID_SIZE     0x10
#endif /* __ASM__ */

#define LIMINE_MEDIA_TYPE_GENERIC 0
#define LIMINE_MEDIA_TYPE_OPTICAL 1
#define LIMINE_MEDIA_TYPE_TFTP    2

#ifndef __ASM__
  struct limine_file {
    u64 revision;
    LIMINE_PTR(void*) address;
    u64 size;
    LIMINE_PTR(char*) path;
    LIMINE_PTR(char*) string;
    u32 media_type;
    u32 unused;
    u8 tftp_ipv4[4];
    u32 tftp_port;
    u32 partition_index;
    u32 mbr_disk_id;
    struct limine_uuid gpt_disk_uuid;
    struct limine_uuid gpt_part_uuid;
    struct limine_uuid part_uuid;
  };
#else
#  define LIMINE_FILE_REVISION_OFFSET        0x0
#  define LIMINE_FILE_ADDRESS_OFFSET         0x8
#  define LIMINE_FILE_SIZE_OFFSET            0x10
#  define LIMINE_FILE_PATH_OFFSET            0x18
#  define LIMINE_FILE_STRING_OFFSET          0x20
#  define LIMINE_FILE_MEDIA_TYPE_OFFSET      0x28
#  define LIMINE_FILE_UNUSED_OFFSET          0x2C
#  define LIMINE_FILE_TFTP_IPV4_OFFSET       0x30
#  define LIMINE_FILE_TFTP_PORT_OFFSET       0x34
#  define LIMINE_FILE_PARTITION_INDEX_OFFSET 0x38
#  define LIMINE_FILE_MBR_DISK_ID_OFFSET     0x3C
#  define LIMINE_FILE_GPT_DISK_UUID_OFFSET   0x40
#  define LIMINE_FILE_GPT_PART_UUID_OFFSET   0x50
#  define LIMINE_FILE_PART_UUID_OFFSET       0x60
#  define LIMINE_FILE_SIZE                   0x70
#endif /* __ASM__ */

#define LIMINE_BOOTLOADER_INFO_REQUEST_ID                                      \
  LIMINE_COMMON_MAGIC, 0xf55038d8e2a1202f, 0x279426fcf5f59740

#ifndef __ASM__
  struct limine_bootloader_info_response {
    u64 revision;
    LIMINE_PTR(char*) name;
    LIMINE_PTR(char*) version;
  };

  struct limine_bootloader_info_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_bootloader_info_response*) response;
  };
#else
#  define LIMINE_BOOTLOADER_INFO_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_BOOTLOADER_INFO_RESPONSE_NAME_OFFSET     0x8
#  define LIMINE_BOOTLOADER_INFO_RESPONSE_VERSION_OFFSET  0x10
#  define LIMINE_BOOTLOADER_INFO_RESPONSE_SIZE            0x18

#  define LIMINE_BOOTLOADER_INFO_REQUEST_ID_OFFSET       0x0
#  define LIMINE_BOOTLOADER_INFO_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_BOOTLOADER_INFO_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_BOOTLOADER_INFO_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_EXECUTABLE_CMDLINE_REQUEST_ID                                   \
  LIMINE_COMMON_MAGIC, 0x4b161536e598651e, 0xb390ad4a2f1f303a

#ifndef __ASM__
  struct limine_executable_cmdline_response {
    u64 revision;
    LIMINE_PTR(char*) cmdline;
  };

  struct limine_executable_cmdline_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_executable_cmdline_response*) response;
  };
#else
#  define LIMINE_EXECUTABLE_CMDLINE_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_EXECUTABLE_CMDLINE_RESPONSE_CMDLINE_OFFSET  0x8
#  define LIMINE_EXECUTABLE_CMDLINE_RESPONSE_SIZE            0x10

#  define LIMINE_EXECUTABLE_CMDLINE_REQUEST_ID_OFFSET       0x0
#  define LIMINE_EXECUTABLE_CMDLINE_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_EXECUTABLE_CMDLINE_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_EXECUTABLE_CMDLINE_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_FIRMWARE_TYPE_REQUEST_ID                                        \
  LIMINE_COMMON_MAGIC, 0x8c2f75d90bef28a8, 0x7045a4688eac00c3

#define LIMINE_FIRMWARE_TYPE_X86BIOS 0
#define LIMINE_FIRMWARE_TYPE_EFI32   1
#define LIMINE_FIRMWARE_TYPE_EFI64   2
#define LIMINE_FIRMWARE_TYPE_SBI     3

#ifndef __ASM__
  struct limine_firmware_type_response {
    u64 revision;
    u64 firmware_type;
  };

  struct limine_firmware_type_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_firmware_type_response*) response;
  };
#else
#  define LIMINE_FIRMWARE_TYPE_RESPONSE_REVISION_OFFSET      0x0
#  define LIMINE_FIRMWARE_TYPE_RESPONSE_FIRMWARE_TYPE_OFFSET 0x8
#  define LIMINE_FIRMWARE_TYPE_RESPONSE_SIZE                 0x10

#  define LIMINE_FIRMWARE_TYPE_REQUEST_ID_OFFSET       0x0
#  define LIMINE_FIRMWARE_TYPE_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_FIRMWARE_TYPE_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_FIRMWARE_TYPE_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_STACK_SIZE_REQUEST_ID                                           \
  LIMINE_COMMON_MAGIC, 0x224ef0460a8e8926, 0xe1cb0fc25f46ea3d

#ifndef __ASM__
  struct limine_stack_size_response {
    u64 revision;
  };

  struct limine_stack_size_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_stack_size_response*) response;
    u64 stack_size;
  };
#else
#  define LIMINE_STACK_SIZE_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_STACK_SIZE_RESPONSE_SIZE            0x8

#  define LIMINE_STACK_SIZE_REQUEST_ID_OFFSET         0x0
#  define LIMINE_STACK_SIZE_REQUEST_REVISION_OFFSET   0x20
#  define LIMINE_STACK_SIZE_REQUEST_RESPONSE_OFFSET   0x28
#  define LIMINE_STACK_SIZE_REQUEST_STACK_SIZE_OFFSET 0x30
#  define LIMINE_STACK_SIZE_REQUEST_SIZE              0x38
#endif /* __ASM__ */

#define LIMINE_HHDM_REQUEST_ID                                                 \
  LIMINE_COMMON_MAGIC, 0x48dcf1cb8ad2b852, 0x63984e959a98244b

#ifndef __ASM__
  struct limine_hhdm_response {
    u64 revision;
    u64 offset;
  };

  struct limine_hhdm_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_hhdm_response*) response;
  };
#else
#  define LIMINE_HHDM_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_HHDM_RESPONSE_OFFSET_OFFSET   0x8
#  define LIMINE_HHDM_RESPONSE_SIZE            0x10

#  define LIMINE_HHDM_REQUEST_ID_OFFSET       0x0
#  define LIMINE_HHDM_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_HHDM_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_HHDM_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_FRAMEBUFFER_REQUEST_ID                                          \
  LIMINE_COMMON_MAGIC, 0x9d5827dcd881dd75, 0xa3148604f6fab11b

#define LIMINE_FRAMEBUFFER_RGB 1

#define LIMINE_FRAMEBUFFER_ROTATE_0   0
#define LIMINE_FRAMEBUFFER_ROTATE_90  1
#define LIMINE_FRAMEBUFFER_ROTATE_180 2
#define LIMINE_FRAMEBUFFER_ROTATE_270 3

#ifndef __ASM__
  struct limine_video_mode {
    u64 pitch;
    u64 width;
    u64 height;
    u16 bpp;
    u8 memory_model;
    u8 red_mask_size;
    u8 red_mask_shift;
    u8 green_mask_size;
    u8 green_mask_shift;
    u8 blue_mask_size;
    u8 blue_mask_shift;
  };

  struct limine_framebuffer {
    LIMINE_PTR(void*) address;
    u64 width;
    u64 height;
    u64 pitch;
    u16 bpp;
    u8 memory_model;
    u8 red_mask_size;
    u8 red_mask_shift;
    u8 green_mask_size;
    u8 green_mask_shift;
    u8 blue_mask_size;
    u8 blue_mask_shift;
    u8 unused[7];
    u64 edid_size;
    LIMINE_PTR(void*) edid;
    /* Response revision 1 */
    u64 mode_count;
    LIMINE_PTR(struct limine_video_mode**) modes;
    /* Response revision 2 */
    u64 upright_rotation;
  };

  struct limine_framebuffer_response {
    u64 revision;
    u64 framebuffer_count;
    LIMINE_PTR(struct limine_framebuffer**) framebuffers;
  };

  struct limine_framebuffer_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_framebuffer_response*) response;
  };
#else
#  define LIMINE_VIDEO_MODE_PITCH_OFFSET            0x0
#  define LIMINE_VIDEO_MODE_WIDTH_OFFSET            0x8
#  define LIMINE_VIDEO_MODE_HEIGHT_OFFSET           0x10
#  define LIMINE_VIDEO_MODE_BPP_OFFSET              0x18
#  define LIMINE_VIDEO_MODE_MEMORY_MODEL_OFFSET     0x1A
#  define LIMINE_VIDEO_MODE_RED_MASK_SIZE_OFFSET    0x1B
#  define LIMINE_VIDEO_MODE_RED_MASK_SHIFT_OFFSET   0x1C
#  define LIMINE_VIDEO_MODE_GREEN_MASK_SIZE_OFFSET  0x1D
#  define LIMINE_VIDEO_MODE_GREEN_MASK_SHIFT_OFFSET 0x1E
#  define LIMINE_VIDEO_MODE_BLUE_MASK_SIZE_OFFSET   0x1F
#  define LIMINE_VIDEO_MODE_BLUE_MASK_SHIFT_OFFSET  0x20
#  define LIMINE_VIDEO_MODE_SIZE                    0x28

#  define LIMINE_FRAMEBUFFER_ADDRESS_OFFSET          0x0
#  define LIMINE_FRAMEBUFFER_WIDTH_OFFSET            0x8
#  define LIMINE_FRAMEBUFFER_HEIGHT_OFFSET           0x10
#  define LIMINE_FRAMEBUFFER_PITCH_OFFSET            0x18
#  define LIMINE_FRAMEBUFFER_BPP_OFFSET              0x20
#  define LIMINE_FRAMEBUFFER_MEMORY_MODEL_OFFSET     0x22
#  define LIMINE_FRAMEBUFFER_RED_MASK_SIZE_OFFSET    0x23
#  define LIMINE_FRAMEBUFFER_RED_MASK_SHIFT_OFFSET   0x24
#  define LIMINE_FRAMEBUFFER_GREEN_MASK_SIZE_OFFSET  0x25
#  define LIMINE_FRAMEBUFFER_GREEN_MASK_SHIFT_OFFSET 0x26
#  define LIMINE_FRAMEBUFFER_BLUE_MASK_SIZE_OFFSET   0x27
#  define LIMINE_FRAMEBUFFER_BLUE_MASK_SHIFT_OFFSET  0x28
#  define LIMINE_FRAMEBUFFER_UNUSED_OFFSET           0x29
#  define LIMINE_FRAMEBUFFER_EDID_SIZE_OFFSET        0x30
#  define LIMINE_FRAMEBUFFER_EDID_OFFSET             0x38
#  define LIMINE_FRAMEBUFFER_MODE_COUNT_OFFSET       0x40
#  define LIMINE_FRAMEBUFFER_MODES_OFFSET            0x48
#  define LIMINE_FRAMEBUFFER_UPRIGHT_ROTATION_OFFSET 0x50
#  define LIMINE_FRAMEBUFFER_SIZE                    0x58

#  define LIMINE_FRAMEBUFFER_RESPONSE_REVISION_OFFSET          0x0
#  define LIMINE_FRAMEBUFFER_RESPONSE_FRAMEBUFFER_COUNT_OFFSET 0x8
#  define LIMINE_FRAMEBUFFER_RESPONSE_FRAMEBUFFERS_OFFSET      0x10
#  define LIMINE_FRAMEBUFFER_RESPONSE_SIZE                     0x18

#  define LIMINE_FRAMEBUFFER_REQUEST_ID_OFFSET       0x0
#  define LIMINE_FRAMEBUFFER_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_FRAMEBUFFER_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_FRAMEBUFFER_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_FLANTERM_FB_INIT_PARAMS_REQUEST_ID                              \
  LIMINE_COMMON_MAGIC, 0x3259399fe7c5f126, 0xe01c1c8c5db9d1a9

#define LIMINE_FLANTERM_FB_ROTATE_0   0
#define LIMINE_FLANTERM_FB_ROTATE_90  1
#define LIMINE_FLANTERM_FB_ROTATE_180 2
#define LIMINE_FLANTERM_FB_ROTATE_270 3

#ifndef __ASM__
  struct limine_flanterm_fb_init_params {
    LIMINE_PTR(u32*) canvas;
    u64 canvas_size;
    u32 ansi_colours[8];
    u32 ansi_bright_colours[8];
    u32 default_bg;
    u32 default_fg;
    u32 default_bg_bright;
    u32 default_fg_bright;
    LIMINE_PTR(void*) font;
    u64 font_width;
    u64 font_height;
    u64 font_spacing;
    u64 font_scale_x;
    u64 font_scale_y;
    u64 margin;
    u64 rotation;
  };

  struct limine_flanterm_fb_init_params_response {
    u64 revision;
    u64 entry_count;
    LIMINE_PTR(struct limine_flanterm_fb_init_params**) entries;
  };

  struct limine_flanterm_fb_init_params_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_flanterm_fb_init_params_response*) response;
  };
#else
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_CANVAS_OFFSET              0x0
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_CANVAS_SIZE_OFFSET         0x8
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_ANSI_COLOURS_OFFSET        0x10
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_ANSI_BRIGHT_COLOURS_OFFSET 0x30
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_DEFAULT_BG_OFFSET          0x50
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_DEFAULT_FG_OFFSET          0x54
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_DEFAULT_BG_BRIGHT_OFFSET   0x58
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_DEFAULT_FG_BRIGHT_OFFSET   0x5C
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_FONT_OFFSET                0x60
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_FONT_WIDTH_OFFSET          0x68
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_FONT_HEIGHT_OFFSET         0x70
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_FONT_SPACING_OFFSET        0x78
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_FONT_SCALE_X_OFFSET        0x80
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_FONT_SCALE_Y_OFFSET        0x88
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_MARGIN_OFFSET              0x90
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_ROTATION_OFFSET            0x98
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_SIZE                       0xA0

#  define LIMINE_FLANTERM_FB_INIT_PARAMS_RESPONSE_REVISION_OFFSET    0x0
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_RESPONSE_ENTRY_COUNT_OFFSET 0x8
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_RESPONSE_ENTRIES_OFFSET     0x10
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_RESPONSE_SIZE               0x18

#  define LIMINE_FLANTERM_FB_INIT_PARAMS_REQUEST_ID_OFFSET       0x0
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_FLANTERM_FB_INIT_PARAMS_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_PAGING_MODE_REQUEST_ID                                          \
  LIMINE_COMMON_MAGIC, 0x95c1a0edab0944cb, 0xa4e5cb3842f7488a

#define LIMINE_PAGING_MODE_X86_64_4LVL    0
#define LIMINE_PAGING_MODE_X86_64_5LVL    1
#define LIMINE_PAGING_MODE_X86_64_MIN     LIMINE_PAGING_MODE_X86_64_4LVL
#define LIMINE_PAGING_MODE_X86_64_DEFAULT LIMINE_PAGING_MODE_X86_64_4LVL

#ifndef __ASM__
  struct limine_paging_mode_response {
    u64 revision;
    u64 mode;
  };

  struct limine_paging_mode_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_paging_mode_response*) response;
    u64 mode;
    u64 max_mode;
    u64 min_mode;
  };
#else
#  define LIMINE_PAGING_MODE_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_PAGING_MODE_RESPONSE_MODE_OFFSET     0x8
#  define LIMINE_PAGING_MODE_RESPONSE_SIZE            0x10

#  define LIMINE_PAGING_MODE_REQUEST_ID_OFFSET       0x0
#  define LIMINE_PAGING_MODE_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_PAGING_MODE_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_PAGING_MODE_REQUEST_MODE_OFFSET     0x30
#  define LIMINE_PAGING_MODE_REQUEST_MAX_MODE_OFFSET 0x38
#  define LIMINE_PAGING_MODE_REQUEST_MIN_MODE_OFFSET 0x40
#  define LIMINE_PAGING_MODE_REQUEST_SIZE            0x48
#endif /* __ASM__ */

#define LIMINE_MP_REQUEST_ID                                                   \
  LIMINE_COMMON_MAGIC, 0x95a67b819a1b857e, 0xa0b61b723b6a73e0

#define LIMINE_MP_RESPONSE_X86_64_X2APIC (1 << 0)
#define LIMINE_MP_REQUEST_X86_64_X2APIC  (1 << 0)

#ifndef __ASM__
  struct limine_mp_info;

  typedef void (*limine_goto_address)(struct limine_mp_info*);

  struct limine_mp_info {
    u32 processor_id;
    u32 lapic_id;
    u64 reserved;
    LIMINE_PTR(limine_goto_address) goto_address;
    u64 extra_argument;
  };

  struct limine_mp_response {
    u64 revision;
    u32 flags;
    u32 bsp_lapic_id;
    u64 cpu_count;
    LIMINE_PTR(struct limine_mp_info**) cpus;
  };

  struct limine_mp_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_mp_response*) response;
    u64 flags;
  };
#else
#  define LIMINE_MP_INFO_PROCESSOR_ID_OFFSET   0x0
#  define LIMINE_MP_INFO_LAPIC_ID_OFFSET       0x4
#  define LIMINE_MP_INFO_RESERVED_OFFSET       0x8
#  define LIMINE_MP_INFO_GOTO_ADDRESS_OFFSET   0x10
#  define LIMINE_MP_INFO_EXTRA_ARGUMENT_OFFSET 0x18
#  define LIMINE_MP_INFO_SIZE                  0x20

#  define LIMINE_MP_RESPONSE_REVISION_OFFSET     0x0
#  define LIMINE_MP_RESPONSE_FLAGS_OFFSET        0x8
#  define LIMINE_MP_RESPONSE_BSP_LAPIC_ID_OFFSET 0xC
#  define LIMINE_MP_RESPONSE_CPU_COUNT_OFFSET    0x10
#  define LIMINE_MP_RESPONSE_CPUS_OFFSET         0x18
#  define LIMINE_MP_RESPONSE_SIZE                0x20

#  define LIMINE_MP_REQUEST_ID_OFFSET       0x0
#  define LIMINE_MP_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_MP_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_MP_REQUEST_FLAGS_OFFSET    0x30
#  define LIMINE_MP_REQUEST_SIZE            0x38
#endif /* __ASM__ */

#define LIMINE_MEMMAP_REQUEST_ID                                               \
  LIMINE_COMMON_MAGIC, 0x67cf3d9d378a806f, 0xe304acdfc50c3c62

#define LIMINE_MEMMAP_USABLE                 0
#define LIMINE_MEMMAP_RESERVED               1
#define LIMINE_MEMMAP_ACPI_RECLAIMABLE       2
#define LIMINE_MEMMAP_ACPI_NVS               3
#define LIMINE_MEMMAP_BAD_MEMORY             4
#define LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE 5
#define LIMINE_MEMMAP_EXECUTABLE_AND_MODULES 6
#define LIMINE_MEMMAP_FRAMEBUFFER            7
#define LIMINE_MEMMAP_RESERVED_MAPPED        8

#ifndef __ASM__
  struct limine_memmap_entry {
    u64 base;
    u64 length;
    u64 type;
  };

  struct limine_memmap_response {
    u64 revision;
    u64 entry_count;
    LIMINE_PTR(struct limine_memmap_entry**) entries;
  };

  struct limine_memmap_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_memmap_response*) response;
  };
#else
#  define LIMINE_MEMMAP_ENTRY_BASE_OFFSET   0x0
#  define LIMINE_MEMMAP_ENTRY_LENGTH_OFFSET 0x8
#  define LIMINE_MEMMAP_ENTRY_TYPE_OFFSET   0x10
#  define LIMINE_MEMMAP_ENTRY_SIZE          0x18

#  define LIMINE_MEMMAP_RESPONSE_REVISION_OFFSET    0x0
#  define LIMINE_MEMMAP_RESPONSE_ENTRY_COUNT_OFFSET 0x8
#  define LIMINE_MEMMAP_RESPONSE_ENTRIES_OFFSET     0x10
#  define LIMINE_MEMMAP_RESPONSE_SIZE               0x18

#  define LIMINE_MEMMAP_REQUEST_ID_OFFSET       0x0
#  define LIMINE_MEMMAP_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_MEMMAP_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_MEMMAP_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_ENTRY_POINT_REQUEST_ID                                          \
  LIMINE_COMMON_MAGIC, 0x13d86c035a1cd3e1, 0x2b0caa89d8f3026a

#ifndef __ASM__
  typedef void (*limine_entry_point)(void);

  struct limine_entry_point_response {
    u64 revision;
  };

  struct limine_entry_point_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_entry_point_response*) response;
    LIMINE_PTR(limine_entry_point) entry;
  };
#else
#  define LIMINE_ENTRY_POINT_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_ENTRY_POINT_RESPONSE_SIZE            0x8

#  define LIMINE_ENTRY_POINT_REQUEST_ID_OFFSET       0x0
#  define LIMINE_ENTRY_POINT_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_ENTRY_POINT_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_ENTRY_POINT_REQUEST_ENTRY_OFFSET    0x30
#  define LIMINE_ENTRY_POINT_REQUEST_SIZE            0x38
#endif /* __ASM__ */

#define LIMINE_EXECUTABLE_FILE_REQUEST_ID                                      \
  LIMINE_COMMON_MAGIC, 0xad97e90e83f1ed67, 0x31eb5d1c5ff23b69

#ifndef __ASM__
  struct limine_executable_file_response {
    u64 revision;
    LIMINE_PTR(struct limine_file*) executable_file;
  };

  struct limine_executable_file_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_executable_file_response*) response;
  };
#else
#  define LIMINE_EXECUTABLE_FILE_RESPONSE_REVISION_OFFSET        0x0
#  define LIMINE_EXECUTABLE_FILE_RESPONSE_EXECUTABLE_FILE_OFFSET 0x8
#  define LIMINE_EXECUTABLE_FILE_RESPONSE_SIZE                   0x10

#  define LIMINE_EXECUTABLE_FILE_REQUEST_ID_OFFSET       0x0
#  define LIMINE_EXECUTABLE_FILE_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_EXECUTABLE_FILE_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_EXECUTABLE_FILE_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_MODULE_REQUEST_ID                                               \
  LIMINE_COMMON_MAGIC, 0x3e7e279702be32af, 0xca1c4f3bd1280cee

#define LIMINE_INTERNAL_MODULE_REQUIRED   (1 << 0)
#define LIMINE_INTERNAL_MODULE_COMPRESSED (1 << 1)

#ifndef __ASM__
  struct limine_internal_module {
    LIMINE_PTR(const char*) path;
    LIMINE_PTR(const char*) string;
    u64 flags;
  };

  struct limine_module_response {
    u64 revision;
    u64 module_count;
    LIMINE_PTR(struct limine_file**) modules;
  };

  struct limine_module_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_module_response*) response;

    u64 internal_module_count;
    LIMINE_PTR(struct limine_internal_module**) internal_modules;
  };
#else
#  define LIMINE_INTERNAL_MODULE_PATH_OFFSET   0x0
#  define LIMINE_INTERNAL_MODULE_STRING_OFFSET 0x8
#  define LIMINE_INTERNAL_MODULE_FLAGS_OFFSET  0x10
#  define LIMINE_INTERNAL_MODULE_SIZE          0x18

#  define LIMINE_MODULE_RESPONSE_REVISION_OFFSET     0x0
#  define LIMINE_MODULE_RESPONSE_MODULE_COUNT_OFFSET 0x8
#  define LIMINE_MODULE_RESPONSE_MODULES_OFFSET      0x10
#  define LIMINE_MODULE_RESPONSE_SIZE                0x18

#  define LIMINE_MODULE_REQUEST_ID_OFFSET                    0x0
#  define LIMINE_MODULE_REQUEST_REVISION_OFFSET              0x20
#  define LIMINE_MODULE_REQUEST_RESPONSE_OFFSET              0x28
#  define LIMINE_MODULE_REQUEST_INTERNAL_MODULE_COUNT_OFFSET 0x30
#  define LIMINE_MODULE_REQUEST_INTERNAL_MODULES_OFFSET      0x38
#  define LIMINE_MODULE_REQUEST_SIZE                         0x40
#endif /* __ASM__ */

#define LIMINE_RSDP_REQUEST_ID                                                 \
  LIMINE_COMMON_MAGIC, 0xc5e77b6b397e7b43, 0x27637845accdcf3c

#ifndef __ASM__
  struct limine_rsdp_response {
    u64 revision;
    LIMINE_PTR(void*) address;
  };

  struct limine_rsdp_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_rsdp_response*) response;
  };
#else
#  define LIMINE_RSDP_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_RSDP_RESPONSE_ADDRESS_OFFSET  0x8
#  define LIMINE_RSDP_RESPONSE_SIZE            0x10

#  define LIMINE_RSDP_REQUEST_ID_OFFSET       0x0
#  define LIMINE_RSDP_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_RSDP_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_RSDP_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_SMBIOS_REQUEST_ID                                               \
  LIMINE_COMMON_MAGIC, 0x9e9046f11e095391, 0xaa4a520fefbde5ee

#ifndef __ASM__
  struct limine_smbios_response {
    u64 revision;
    LIMINE_PTR(void*) entry_32;
    LIMINE_PTR(void*) entry_64;
  };

  struct limine_smbios_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_smbios_response*) response;
  };
#else
#  define LIMINE_SMBIOS_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_SMBIOS_RESPONSE_ENTRY_32_OFFSET 0x8
#  define LIMINE_SMBIOS_RESPONSE_ENTRY_64_OFFSET 0x10
#  define LIMINE_SMBIOS_RESPONSE_SIZE            0x18

#  define LIMINE_SMBIOS_REQUEST_ID_OFFSET       0x0
#  define LIMINE_SMBIOS_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_SMBIOS_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_SMBIOS_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_EFI_SYSTEM_TABLE_REQUEST_ID                                     \
  LIMINE_COMMON_MAGIC, 0x5ceba5163eaaf6d6, 0x0a6981610cf65fcc

#ifndef __ASM__
  struct limine_efi_system_table_response {
    u64 revision;
    LIMINE_PTR(void*) address;
  };

  struct limine_efi_system_table_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_efi_system_table_response*) response;
  };
#else
#  define LIMINE_EFI_SYSTEM_TABLE_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_EFI_SYSTEM_TABLE_RESPONSE_ADDRESS_OFFSET  0x8
#  define LIMINE_EFI_SYSTEM_TABLE_RESPONSE_SIZE            0x10

#  define LIMINE_EFI_SYSTEM_TABLE_REQUEST_ID_OFFSET       0x0
#  define LIMINE_EFI_SYSTEM_TABLE_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_EFI_SYSTEM_TABLE_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_EFI_SYSTEM_TABLE_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_TPM_EVENT_LOG_REQUEST_ID                                        \
  LIMINE_COMMON_MAGIC, 0x98e094fc7e76e979, 0xee8d8775c54e1d1f

#define LIMINE_TPM_EVENT_LOG_FORMAT_TCG_1_2 1
#define LIMINE_TPM_EVENT_LOG_FORMAT_TCG_2   2

#ifndef __ASM__
  struct limine_tpm_event_log_response {
    u64 revision;
    u64 format;
    u64 size;
    LIMINE_PTR(void*) address;
  };

  struct limine_tpm_event_log_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_tpm_event_log_response*) response;
  };
#else
#  define LIMINE_TPM_EVENT_LOG_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_TPM_EVENT_LOG_RESPONSE_FORMAT_OFFSET   0x8
#  define LIMINE_TPM_EVENT_LOG_RESPONSE_SIZE_OFFSET     0x10
#  define LIMINE_TPM_EVENT_LOG_RESPONSE_ADDRESS_OFFSET  0x18
#  define LIMINE_TPM_EVENT_LOG_RESPONSE_SIZE            0x20

#  define LIMINE_TPM_EVENT_LOG_REQUEST_ID_OFFSET       0x0
#  define LIMINE_TPM_EVENT_LOG_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_TPM_EVENT_LOG_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_TPM_EVENT_LOG_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_EFI_MEMMAP_REQUEST_ID                                           \
  LIMINE_COMMON_MAGIC, 0x7df62a431d6872d5, 0xa4fcdfb3e57306c8

#ifndef __ASM__
  struct limine_efi_memmap_response {
    u64 revision;
    LIMINE_PTR(void*) memmap;
    u64 memmap_size;
    u64 desc_size;
    u64 desc_version;
  };

  struct limine_efi_memmap_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_efi_memmap_response*) response;
  };
#else
#  define LIMINE_EFI_MEMMAP_RESPONSE_REVISION_OFFSET     0x0
#  define LIMINE_EFI_MEMMAP_RESPONSE_MEMMAP_OFFSET       0x8
#  define LIMINE_EFI_MEMMAP_RESPONSE_MEMMAP_SIZE_OFFSET  0x10
#  define LIMINE_EFI_MEMMAP_RESPONSE_DESC_SIZE_OFFSET    0x18
#  define LIMINE_EFI_MEMMAP_RESPONSE_DESC_VERSION_OFFSET 0x20
#  define LIMINE_EFI_MEMMAP_RESPONSE_SIZE                0x28

#  define LIMINE_EFI_MEMMAP_REQUEST_ID_OFFSET       0x0
#  define LIMINE_EFI_MEMMAP_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_EFI_MEMMAP_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_EFI_MEMMAP_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_DATE_AT_BOOT_REQUEST_ID                                         \
  LIMINE_COMMON_MAGIC, 0x502746e184c088aa, 0xfbc5ec83e6327893

#ifndef __ASM__
  struct limine_date_at_boot_response {
    u64 revision;
    i64 timestamp;
  };

  struct limine_date_at_boot_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_date_at_boot_response*) response;
  };
#else
#  define LIMINE_DATE_AT_BOOT_RESPONSE_REVISION_OFFSET  0x0
#  define LIMINE_DATE_AT_BOOT_RESPONSE_TIMESTAMP_OFFSET 0x8
#  define LIMINE_DATE_AT_BOOT_RESPONSE_SIZE             0x10

#  define LIMINE_DATE_AT_BOOT_REQUEST_ID_OFFSET       0x0
#  define LIMINE_DATE_AT_BOOT_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_DATE_AT_BOOT_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_DATE_AT_BOOT_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_EXECUTABLE_ADDRESS_REQUEST_ID                                   \
  LIMINE_COMMON_MAGIC, 0x71ba76863cc55f63, 0xb2644a48c516a487

#ifndef __ASM__
  struct limine_executable_address_response {
    u64 revision;
    u64 physical_base;
    u64 virtual_base;
  };

  struct limine_executable_address_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_executable_address_response*) response;
  };
#else
#  define LIMINE_EXECUTABLE_ADDRESS_RESPONSE_REVISION_OFFSET      0x0
#  define LIMINE_EXECUTABLE_ADDRESS_RESPONSE_PHYSICAL_BASE_OFFSET 0x8
#  define LIMINE_EXECUTABLE_ADDRESS_RESPONSE_VIRTUAL_BASE_OFFSET  0x10
#  define LIMINE_EXECUTABLE_ADDRESS_RESPONSE_SIZE                 0x18

#  define LIMINE_EXECUTABLE_ADDRESS_REQUEST_ID_OFFSET       0x0
#  define LIMINE_EXECUTABLE_ADDRESS_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_EXECUTABLE_ADDRESS_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_EXECUTABLE_ADDRESS_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_DTB_REQUEST_ID                                                  \
  LIMINE_COMMON_MAGIC, 0xb40ddb48fb54bac7, 0x545081493f81ffb7

#ifndef __ASM__
  struct limine_dtb_response {
    u64 revision;
    LIMINE_PTR(void*) dtb_ptr;
  };

  struct limine_dtb_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_dtb_response*) response;
  };
#else
#  define LIMINE_DTB_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_DTB_RESPONSE_DTB_PTR_OFFSET  0x8
#  define LIMINE_DTB_RESPONSE_SIZE            0x10

#  define LIMINE_DTB_REQUEST_ID_OFFSET       0x0
#  define LIMINE_DTB_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_DTB_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_DTB_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_RISCV_BSP_HARTID_REQUEST_ID                                     \
  LIMINE_COMMON_MAGIC, 0x1369359f025525f9, 0x2ff2a56178391bb6

#ifndef __ASM__
  struct limine_riscv_bsp_hartid_response {
    u64 revision;
    u64 bsp_hartid;
  };

  struct limine_riscv_bsp_hartid_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_riscv_bsp_hartid_response*) response;
  };
#else
#  define LIMINE_RISCV_BSP_HARTID_RESPONSE_REVISION_OFFSET   0x0
#  define LIMINE_RISCV_BSP_HARTID_RESPONSE_BSP_HARTID_OFFSET 0x8
#  define LIMINE_RISCV_BSP_HARTID_RESPONSE_SIZE              0x10

#  define LIMINE_RISCV_BSP_HARTID_REQUEST_ID_OFFSET       0x0
#  define LIMINE_RISCV_BSP_HARTID_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_RISCV_BSP_HARTID_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_RISCV_BSP_HARTID_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_BOOTLOADER_PERFORMANCE_REQUEST_ID                               \
  LIMINE_COMMON_MAGIC, 0x6b50ad9bf36d13ad, 0xdc4c7e88fc759e17

#ifndef __ASM__
  struct limine_bootloader_performance_response {
    u64 revision;
    u64 reset_usec;
    u64 init_usec;
    u64 exec_usec;
  };

  struct limine_bootloader_performance_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_bootloader_performance_response*) response;
  };
#else
#  define LIMINE_BOOTLOADER_PERFORMANCE_RESPONSE_REVISION_OFFSET   0x0
#  define LIMINE_BOOTLOADER_PERFORMANCE_RESPONSE_RESET_USEC_OFFSET 0x8
#  define LIMINE_BOOTLOADER_PERFORMANCE_RESPONSE_INIT_USEC_OFFSET  0x10
#  define LIMINE_BOOTLOADER_PERFORMANCE_RESPONSE_EXEC_USEC_OFFSET  0x18
#  define LIMINE_BOOTLOADER_PERFORMANCE_RESPONSE_SIZE              0x20

#  define LIMINE_BOOTLOADER_PERFORMANCE_REQUEST_ID_OFFSET       0x0
#  define LIMINE_BOOTLOADER_PERFORMANCE_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_BOOTLOADER_PERFORMANCE_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_BOOTLOADER_PERFORMANCE_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_X86_64_KEEP_IOMMU_REQUEST_ID                                    \
  LIMINE_COMMON_MAGIC, 0x8ebaabe51f490179, 0x2aa86a59ffb4ab0f

#ifndef __ASM__
  struct limine_x86_64_keep_iommu_response {
    u64 revision;
  };

  struct limine_x86_64_keep_iommu_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_x86_64_keep_iommu_response*) response;
  };
#else
#  define LIMINE_X86_64_KEEP_IOMMU_RESPONSE_REVISION_OFFSET 0x0
#  define LIMINE_X86_64_KEEP_IOMMU_RESPONSE_SIZE            0x8

#  define LIMINE_X86_64_KEEP_IOMMU_REQUEST_ID_OFFSET       0x0
#  define LIMINE_X86_64_KEEP_IOMMU_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_X86_64_KEEP_IOMMU_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_X86_64_KEEP_IOMMU_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_TSC_FREQUENCY_REQUEST_ID                                        \
  LIMINE_COMMON_MAGIC, 0x10f2ee1d87d195e4, 0xf747a2b78f6ddb31

#ifndef __ASM__
  struct limine_tsc_frequency_response {
    u64 revision;
    u64 frequency;
  };

  struct limine_tsc_frequency_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_tsc_frequency_response*) response;
  };
#else
#  define LIMINE_TSC_FREQUENCY_RESPONSE_REVISION_OFFSET  0x0
#  define LIMINE_TSC_FREQUENCY_RESPONSE_FREQUENCY_OFFSET 0x8
#  define LIMINE_TSC_FREQUENCY_RESPONSE_SIZE             0x10

#  define LIMINE_TSC_FREQUENCY_REQUEST_ID_OFFSET       0x0
#  define LIMINE_TSC_FREQUENCY_REQUEST_REVISION_OFFSET 0x20
#  define LIMINE_TSC_FREQUENCY_REQUEST_RESPONSE_OFFSET 0x28
#  define LIMINE_TSC_FREQUENCY_REQUEST_SIZE            0x30
#endif /* __ASM__ */

#define LIMINE_ENTROPY_REQUEST_ID                                              \
  LIMINE_COMMON_MAGIC, 0x65ea80255d5682c5, 0x9117240723f493eb

#ifndef __ASM__
  struct limine_entropy_response {
    u64 revision;
    u64 value_count;
    LIMINE_PTR(u64*) values;
  };

  struct limine_entropy_request {
    u64 id[4];
    u64 revision;
    LIMINE_PTR(struct limine_entropy_response*) response;
    u64 value_count;
  };
#else
#  define LIMINE_ENTROPY_RESPONSE_REVISION_OFFSET    0x0
#  define LIMINE_ENTROPY_RESPONSE_VALUE_COUNT_OFFSET 0x8
#  define LIMINE_ENTROPY_RESPONSE_VALUES_OFFSET      0x10
#  define LIMINE_ENTROPY_RESPONSE_SIZE               0x18

#  define LIMINE_ENTROPY_REQUEST_ID_OFFSET          0x0
#  define LIMINE_ENTROPY_REQUEST_REVISION_OFFSET    0x20
#  define LIMINE_ENTROPY_REQUEST_RESPONSE_OFFSET    0x28
#  define LIMINE_ENTROPY_REQUEST_VALUE_COUNT_OFFSET 0x30
#  define LIMINE_ENTROPY_REQUEST_SIZE               0x38
#endif /* __ASM__ */

#if defined(__cplusplus) && !defined(__ASM__)
} /* extern "C" */
#endif

#endif /* _KERNEL_ARCH_X86_64_LIMINE_HH */
