/*
 * ElAborto offline setup payload.
 *
 * Seeds /data/elaborto/{kstuff,pldmgr}.elf for the offline elfldr autoload and
 * installs the ElAborto browser launcher app (ELAB00001).  Based on Payload
 * Manager's app_installer.c (itsPLK, GPL-3.0; original ftpsrv implementation
 * by John Tornblom).
 */
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <stdarg.h>
#include <unistd.h>
#include <ps5/kernel.h>

typedef struct notify_request {
  char useless1[45];
  char message[3075];
} notify_request_t;
extern int sceKernelSendNotificationRequest(int device, notify_request_t *request, size_t size, int unused);

#define INCASSET(name, file)                                                   \
  __asm__(".section .rodata\n"                                                 \
          ".global " #name "\n"                                                \
          ".global " #name "_end\n"                                            \
          ".global " #name "_size\n"                                           \
          ".align 16\n" #name ":\n"                                            \
          ".incbin \"" file "\"\n" #name "_end:\n" #name "_size:\n"            \
          ".quad " #name "_end - " #name "\n"                                  \
          ".previous\n");                                                      \
  extern const uint8_t name[];                                                 \
  extern const size_t name##_size;

INCASSET(kstuff_elf, "assets/kstuff.elf");
INCASSET(pldmgr_elf, "assets/pldmgr.elf");
INCASSET(param_json, "assets/param.json");
INCASSET(icon0_png, "assets/icon0.png");

int sceAppInstUtilInitialize(void);
int sceAppInstUtilTerminate(void);
int sceAppInstUtilAppInstallAll(void *);
int sceAppInstUtilAppUnInstall(const char *);

static void setup_notify(const char *fmt, ...) {
  notify_request_t req;
  va_list args;
  memset(&req, 0, sizeof(req));
  va_start(args, fmt);
  vsnprintf(req.message, sizeof(req.message), fmt, args);
  va_end(args);
  sceKernelSendNotificationRequest(0, &req, sizeof(req), 0);
}

static void setup_log(const char *msg) {
  FILE *f = fopen("/data/elaborto-setup.log", "a");
  if (f) {
    fprintf(f, "%s\n", msg);
    fclose(f);
  }
  puts(msg);
}

static int mkdir_p(const char *path, mode_t mode) {
  char tmp[256];
  snprintf(tmp, sizeof(tmp), "%s", path);
  size_t len = strlen(tmp);
  if (len == 0)
    return 0;
  if (tmp[len - 1] == '/')
    tmp[len - 1] = '\0';
  for (char *p = tmp + 1; *p; p++) {
    if (*p == '/') {
      *p = '\0';
      if (mkdir(tmp, mode) != 0 && errno != EEXIST)
        return -1;
      *p = '/';
    }
  }
  if (mkdir(tmp, mode) != 0 && errno != EEXIST)
    return -1;
  return 0;
}

static int file_matches(const char *path, const uint8_t *data, size_t size) {
  struct stat st;
  if (stat(path, &st) != 0 || (size_t)st.st_size != size)
    return 0;
  FILE *f = fopen(path, "rb");
  if (!f)
    return 0;
  uint8_t *buf = malloc(size);
  if (!buf) {
    fclose(f);
    return 0;
  }
  int ok = fread(buf, 1, size, f) == size && memcmp(buf, data, size) == 0;
  fclose(f);
  free(buf);
  return ok;
}

static int write_if_needed(const char *path, const uint8_t *data, size_t size,
                           const char *label) {
  if (file_matches(path, data, size)) {
    printf("setup: %s already up to date\n", label);
    return 0;
  }
  FILE *f = fopen(path, "wb");
  if (!f) {
    printf("setup: failed to open %s (errno %d)\n", path, errno);
    return -1;
  }
  if (fwrite(data, 1, size, f) != size) {
    fclose(f);
    printf("setup: failed to write %s\n", label);
    return -1;
  }
  fclose(f);
  printf("setup: wrote %s (%zu bytes)\n", label, size);
  return 0;
}

static int install_app(const char *title_id, const char *dir) {
  int (*sceAppInstUtilAppInstallTitleDir)(const char *, const char *, void *) = 0;
  const char *nid = "Wudg3Xe3heE";
  uint32_t handle;

  if (!kernel_dynlib_handle(-1, "libSceAppInstUtil.sprx", &handle)) {
    sceAppInstUtilAppInstallTitleDir =
        (void *)kernel_dynlib_resolve(-1, handle, nid);
  }
  if (sceAppInstUtilAppInstallTitleDir)
    return sceAppInstUtilAppInstallTitleDir(title_id, dir, 0);
  return sceAppInstUtilAppInstallAll(0);
}

int main(void) {
  const char *title_id = "ELAB00001";
  char base_dir[256], sce_sys_dir[256], param_path[256], icon_path[256];
  char data_dir[256], kstuff_path[256], pldmgr_path[256];

  syscall(SYS_thr_set_name, -1, "elaborto-setup");

  snprintf(data_dir, sizeof(data_dir), "/data/elaborto");
  snprintf(kstuff_path, sizeof(kstuff_path), "%s/kstuff.elf", data_dir);
  snprintf(pldmgr_path, sizeof(pldmgr_path), "%s/pldmgr.elf", data_dir);
  snprintf(base_dir, sizeof(base_dir), "/user/app/%s", title_id);
  snprintf(sce_sys_dir, sizeof(sce_sys_dir), "%s/sce_sys", base_dir);
  snprintf(param_path, sizeof(param_path), "%s/param.json", sce_sys_dir);
  snprintf(icon_path, sizeof(icon_path), "%s/icon0.png", sce_sys_dir);

  if (mkdir_p(data_dir, 0755) != 0) {
    setup_log("setup: failed to create /data/elaborto");
    return 1;
  }

  int failed = 0;
  failed |= write_if_needed(kstuff_path, kstuff_elf, kstuff_elf_size,
                            "kstuff.elf");
  failed |= write_if_needed(pldmgr_path, pldmgr_elf, pldmgr_elf_size,
                            "pldmgr.elf");

  struct stat marker_st;
  int marker_ok = stat("/data/elaborto/app-installed", &marker_st) == 0 &&
                  marker_st.st_size > 0;
  int app_needed = !marker_ok ||
                   !file_matches(param_path, param_json, param_json_size) ||
                   !file_matches(icon_path, icon0_png, icon0_png_size);
  if (!app_needed) {
    setup_log("setup: ElAborto launcher already up to date");
  } else {
    setup_log("setup: installing ElAborto launcher app");
    int err;
    if ((err = sceAppInstUtilInitialize())) {
      printf("setup: sceAppInstUtilInitialize failed 0x%08X\n", err);
      failed = 1;
    } else {
      if (mkdir_p(sce_sys_dir, 0755) != 0 ||
          write_if_needed(param_path, param_json, param_json_size,
                          "param.json") != 0 ||
          write_if_needed(icon_path, icon0_png, icon0_png_size,
                          "icon0.png") != 0) {
        failed = 1;
      } else if ((err = install_app(title_id, "/user/app/"))) {
        printf("setup: install_app failed 0x%08X\n", err);
        failed = 1;
      } else {
        FILE *mf = fopen("/data/elaborto/app-installed", "w");
        if (mf) {
          fputs("ELAB00001\n", mf);
          fclose(mf);
        }
        setup_log("setup: ElAborto launcher installed successfully");
      }
      sceAppInstUtilTerminate();
    }
  }

  if (failed)
  {
    setup_log("setup: finished with errors");
    setup_notify("ElAborto offline setup failed");
  }
  else
  {
    setup_log("setup: done");
    setup_notify("ElAborto offline ready");
  }
  return failed ? 1 : 0;
}
