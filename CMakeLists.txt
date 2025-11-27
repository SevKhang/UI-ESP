SET(SOURCES screens/ui_Screen1.c
    screens/ui_Screen2.c
    screens/ui_Screen3.c
    ui_theme_manager.c
    ui_themes.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    ui_events.c
    images/ui_img_logo_teknix_main_png.c
    images/ui_img_power_png.c
    images/ui_img_wheels_png.c)

add_library(ui ${SOURCES})
