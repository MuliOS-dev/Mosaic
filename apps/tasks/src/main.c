// #include "glibconfig.h"
#include <gtk/gtkcssprovider.h>
#include <libnotify/notification.h>
#include <stddef.h>
#include <stdio.h>
#include <wchar.h>
#define MINIAUDIO_IMPLEMENTATION
#include <cjson/cJSON.h>
#include <glib-object.h>
#include <glib.h>
#include <gtk/gtk.h>
#include <libnotify/notify.h>
#include <miniaudio/miniaudio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

GtkWidget *taskinput;
int DEF_THEME;
int THEME;
ma_engine ENGINE;
ma_sound SOUND;
char *T1 = "resources/styles/sunshine.css";
char *T2 = "resources/styles/dark.css";
char *T3 = "resources/styles/light.css";
GtkCssProvider *CSS;
GtkWidget *window;

typedef struct {
  int id;
  GtkWidget *mbtn;
} MOSAIC_BTN;

int show(char *css) {
  gtk_css_provider_load_from_data(CSS, css, -1, NULL);
  gtk_style_context_add_provider_for_screen(
      gdk_screen_get_default(), GTK_STYLE_PROVIDER(CSS),
      GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
  return 0;
}
void noti_helper(char title[], char body[], char icon[]) {
  NotifyNotification *n = notify_notification_new(title, body, NULL);
  GError *err = NULL;
  GdkPixbuf *icn = gdk_pixbuf_new_from_file(icon, &err);
  notify_notification_set_icon_from_pixbuf(n, icn);
  notify_notification_show(n, NULL);
  g_object_unref(n);
}

void deltask(GtkWidget *btn, gpointer *mosaic_btn_id) {
  gtk_widget_hide(gtk_widget_get_parent(btn));
}

int load_theme(int theme) {
  // printf("got called with %i\n", theme);
  switch (theme) {
  case 0: {
    FILE *cssf = fopen(T1, "r");
    if (cssf == NULL) {
      perror("Theme file not found, falling back to gtk theme.");
      return 1;
    }
    fseek(cssf, 0, SEEK_END);
    long size = ftell(cssf);
    rewind(cssf);
    char cssfb[size + 1];
    size_t n = fread(cssfb, 1, size, cssf);
    cssfb[n] = '\0';
    show(cssfb);
    fclose(cssf);
    // printf("%s\n", cssfb);
    break;
  }
  case 1: {
    FILE *cssf = fopen(T2, "r");
    if (cssf == NULL) {
      perror("Theme file not found, falling back to gtk theme.");
      return 1;
    }
    fseek(cssf, 0, SEEK_END);
    long size = ftell(cssf);
    rewind(cssf);
    char cssfb[size + 1];
    size_t n = fread(cssfb, 1, size, cssf);
    cssfb[n] = '\0';
    show(cssfb);
    // printf("%s\n", cssfb);
    break;
  }
  case 2: {
    FILE *cssf = fopen(T3, "r");
    if (cssf == NULL) {
      perror("Theme file not found, falling back to gtk theme.");
      return 1;
    }
    fseek(cssf, 0, SEEK_END);
    long size = ftell(cssf);
    rewind(cssf);
    char cssfb[size + 1];
    size_t n = fread(cssfb, 1, size, cssf);
    cssfb[n] = '\0';
    show(cssfb);
    // printf("%s\n", cssfb);
    break;
  }
  }
  return 0;
}

int main(int argc, char **argv) {
  gtk_init(&argc, &argv);
  FILE *themefile = fopen("include/deftheme", "r");
  CSS = gtk_css_provider_new();
  if (themefile == NULL) {
    perror("failed to load default theme, falling back.");
    THEME = 0;
  }
  char tbuf[3];
  size_t n = fread(tbuf, 1, sizeof(tbuf) - 1, themefile);
  tbuf[n] = '\0';
  DEF_THEME = atoi(tbuf);
  switch (DEF_THEME) {
  case 0:
    THEME = DEF_THEME;
    break;
  case 1:
    THEME = DEF_THEME;
    break;
  case 2:
    THEME = DEF_THEME;
    break;
  }
  FILE *taskfile = fopen("tasks.json", "r+");
  if (taskfile == NULL) {
    printf("couldnt find the tasks file");
  }
  fseek(taskfile, 0, SEEK_END);
  long size = ftell(taskfile);
  rewind(taskfile);
  char taskbuf[size + 1];
  size_t n1 = fread(taskbuf, 1, size, taskfile);
  taskbuf[n1] = '\0';
  cJSON *taskjson = cJSON_Parse(taskbuf);
  cJSON *tasks = cJSON_GetObjectItemCaseSensitive(taskjson, "tasks");
  cJSON *item = NULL;
  notify_init("Clock");
  load_theme(THEME);
  window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  int i = 0;
  cJSON_ArrayForEach(item, tasks) {
    cJSON *title = cJSON_GetObjectItemCaseSensitive(item, "title");
    if (cJSON_IsString(title)) {
      i += 1;
      GtkWidget *btn = gtk_button_new_with_label(title->valuestring);
      GtkWidget *donebtn = gtk_button_new_from_icon_name("pan-down-symbolic",
                                                         GTK_ICON_SIZE_BUTTON);
      GtkWidget *box1 = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 2);
      gtk_box_pack_start(GTK_BOX(box1), btn, FALSE, FALSE, 0);
      gtk_box_pack_start(GTK_BOX(box1), donebtn, FALSE, FALSE, 0);
      gtk_box_pack_start(GTK_BOX(box), box1, FALSE, FALSE, 0);
      g_signal_connect(btn, "clicked", G_CALLBACK(deltask), &i);
    }
  }
  taskinput = gtk_entry_new();
  gtk_container_add(GTK_CONTAINER(window), box);
  gtk_window_set_title(GTK_WINDOW(window), "Mosaic Tasks");
  g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
  ma_engine_init(NULL, &ENGINE);
  gtk_window_set_default_size(GTK_WINDOW(window), 1300, 650);
  gtk_widget_show_all(window);
  gtk_main();
}
