#if ESTC_USB_CLI_ENABLED
#include <ctype.h>
#include <stddef.h>

#include "nrf_cli.h"

#include "brd_led_ctrl.h"
#include "data_color_cache.h"
#include "utils_color.h"

/* Command handlers */
static void cmd_rgb(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    ASSERT(p_cli);
    ASSERT(p_cli->p_ctx && p_cli->p_iface && p_cli->p_name);

    /* options */
    static const nrf_cli_getopt_option_t m_rgb_opts[] = {
        NRF_CLI_OPT("--red", "-R", "Red [0-255]"),
        NRF_CLI_OPT("--green", "-G", "Green [0-255]"),
        NRF_CLI_OPT("--blue", "-B", "Blue [0-255]"),
    };

    if (nrf_cli_help_requested(p_cli))
    {
        nrf_cli_help_print(p_cli, m_rgb_opts, ARRAY_SIZE(m_rgb_opts));
        return;
    }

    utils_color_hsv_t hsv_color = data_color_cache_get_current();
    utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(&hsv_color);

    if (argc == 1)
    {
        nrf_cli_fprintf(p_cli, NRF_CLI_VT100_COLOR_RED, "R: ");
        nrf_cli_print(p_cli, "%3d ", rgb_color.red);
        nrf_cli_fprintf(p_cli, NRF_CLI_VT100_COLOR_GREEN, "G: ");
        nrf_cli_print(p_cli, "%3d ", rgb_color.green);
        nrf_cli_fprintf(p_cli, NRF_CLI_VT100_COLOR_BLUE, "B: ");
        nrf_cli_print(p_cli, "%3d ", rgb_color.blue);
        return;
    }

    for (size_t i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-R") || !strcmp(argv[i], "--red"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            rgb_color.red = (uint8_t)strtoul(argv[i], NULL, 0);
        }
        else if (!strcmp(argv[i], "-G") || !strcmp(argv[i], "--green"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            rgb_color.green = (uint8_t)strtoul(argv[i], NULL, 0);
        }
        else if (!strcmp(argv[i], "-B") || !strcmp(argv[i], "--blue"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            rgb_color.blue = (uint8_t)strtoul(argv[i], NULL, 0);
        }
        else
        {
            if (argc == 2)
            {
                rgb_color.red = (uint8_t)strtoul(argv[1], NULL, 0);
            }

            if (argc == 3)
            {
                rgb_color.red   = (uint8_t)strtoul(argv[1], NULL, 0);
                rgb_color.green = (uint8_t)strtoul(argv[2], NULL, 0);
            }

            if (argc == 4)
            {
                rgb_color.red   = (uint8_t)strtoul(argv[1], NULL, 0);
                rgb_color.green = (uint8_t)strtoul(argv[2], NULL, 0);
                rgb_color.blue  = (uint8_t)strtoul(argv[3], NULL, 0);
            }
            break;
        }
    }

    hsv_color = utils_color_rgb_to_hsv(&rgb_color);
    data_color_cache_set_current(&hsv_color);

    /* subcommands have their own handlers and they are not processed here */
    brd_led_ctrl_set_rgb(&rgb_color);
    nrf_cli_print(p_cli, "Color set to R=%d G=%d B=%d", rgb_color.red, rgb_color.green, rgb_color.blue);
}

static void cmd_hsv(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    ASSERT(p_cli);
    ASSERT(p_cli->p_ctx && p_cli->p_iface && p_cli->p_name);

    /* options */
    static const nrf_cli_getopt_option_t m_hsv_opts[] = {
        NRF_CLI_OPT("--hue", "-H", "Hue [0-360]"),
        NRF_CLI_OPT("--saturation", "-S", "Saturation [0-100]"),
        NRF_CLI_OPT("--value", "-V", "Value [0-100]"),
    };

    if (nrf_cli_help_requested(p_cli))
    {
        nrf_cli_help_print(p_cli, m_hsv_opts, ARRAY_SIZE(m_hsv_opts));
        return;
    }

    utils_color_hsv_t hsv_color = data_color_cache_get_current();

    if (argc == 1)
    {
        nrf_cli_print(p_cli, "H: %3d\nS: %3d\nV: %3d", hsv_color.hue, hsv_color.saturation, hsv_color.value);
        return;
    }

    for (size_t i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-H") || !strcmp(argv[i], "--hue"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            hsv_color.hue = (uint16_t)strtoul(argv[i], NULL, 0);
        }
        else if (!strcmp(argv[i], "-S") || !strcmp(argv[i], "--saturation"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            hsv_color.saturation = (uint8_t)strtoul(argv[i], NULL, 0);
        }
        else if (!strcmp(argv[i], "-V") || !strcmp(argv[i], "--value"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            hsv_color.value = (uint8_t)strtoul(argv[i], NULL, 0);
        }
        else
        {
            if (argc == 2)
            {
                hsv_color.hue = (uint16_t)strtoul(argv[1], NULL, 0);
            }

            if (argc == 3)
            {
                hsv_color.hue        = (uint16_t)strtoul(argv[1], NULL, 0);
                hsv_color.saturation = (uint8_t)strtoul(argv[2], NULL, 0);
            }

            if (argc == 4)
            {
                hsv_color.hue        = (uint16_t)strtoul(argv[1], NULL, 0);
                hsv_color.saturation = (uint8_t)strtoul(argv[2], NULL, 0);
                hsv_color.value      = (uint8_t)strtoul(argv[3], NULL, 0);
            }
            break;
        }
    }

    /* subcommands have their own handlers and they are not processed here */
    // nrf_cli_error(p_cli, "%s: unknown parameter: %s", argv[0], argv[1]);
    utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(&hsv_color);
    brd_led_ctrl_set_rgb(&rgb_color);
    nrf_cli_print(p_cli, "Color set to H=%d S=%d V=%d", hsv_color.hue, hsv_color.saturation, hsv_color.value);
}

static void cmd_add_rgb_color(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    if (argc != 5)
    {
        nrf_cli_error(p_cli, "%s: bad parameter count", argv[0]);
        return;
    }

    utils_color_rgb_t rgb_color = {
        .red   = (uint8_t)strtoul(argv[1], NULL, 0),
        .green = (uint8_t)strtoul(argv[2], NULL, 0),
        .blue  = (uint8_t)strtoul(argv[3], NULL, 0),
    };
    utils_color_hsv_t hsv_color = utils_color_rgb_to_hsv(&rgb_color);

    switch (data_color_cache_add(argv[4], &hsv_color))
    {
        case DATA_COLOR_CACHE_ERROR_FULL:
            nrf_cli_error(p_cli, "%s: color cache is full. You can use del_color <color_name>", argv[0]);
            break;

        case DATA_COLOR_CACHE_ERROR_NAME_TOO_LONG:
            nrf_cli_error(
                p_cli,
                "%s: color name is too long (max length: %d)",
                argv[0],
                DATA_COLOR_MAX_NAME_STRING_LENGTH - 1
            );
            break;

        case DATA_COLOR_CACHE_SUCCESS:
            nrf_cli_print(p_cli, "Color added");
            break;

        default:
            break;
    }
} //<r> <g> <b> <color_name>

static void cmd_add_hsv_color(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    if (argc != 5)
    {
        nrf_cli_error(p_cli, "%s: bad parameter count", argv[0]);
        return;
    }

    utils_color_hsv_t hsv_color = {
        .hue        = (uint16_t)strtoul(argv[1], NULL, 0),
        .saturation = (uint8_t)strtoul(argv[2], NULL, 0),
        .value      = (uint8_t)strtoul(argv[3], NULL, 0),
    };

    switch (data_color_cache_add(argv[4], &hsv_color))
    {
        case DATA_COLOR_CACHE_ERROR_FULL:
            nrf_cli_error(p_cli, "%s: color cache is full. You can use del_color <color_name>", argv[0]);
            break;

        case DATA_COLOR_CACHE_ERROR_NAME_TOO_LONG:
            nrf_cli_error(
                p_cli,
                "%s: color name is too long (max length: %d)",
                argv[0],
                DATA_COLOR_MAX_NAME_STRING_LENGTH - 1
            );
            break;

        case DATA_COLOR_CACHE_SUCCESS:
            nrf_cli_print(p_cli, "Color added");
            break;

        default:
            break;
    }
} //<h> <s> <v> <color_name>

static void cmd_add_current_color(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    if (argc != 2)
    {
        nrf_cli_error(p_cli, "%s: need a color name", argv[0]);
        return;
    }

    switch (data_color_cache_add_current_to_list(argv[1]))
    {
        case DATA_COLOR_CACHE_ERROR_FULL:
            nrf_cli_error(p_cli, "%s: color cache is full. You can use del_color <color_name>", argv[0]);
            break;

        case DATA_COLOR_CACHE_ERROR_NAME_TOO_LONG:
            nrf_cli_error(
                p_cli,
                "%s: color name is too long (max length: %d)",
                argv[0],
                DATA_COLOR_MAX_NAME_STRING_LENGTH - 1
            );
            break;

        case DATA_COLOR_CACHE_SUCCESS:
            nrf_cli_print(p_cli, "Added current color as %s", argv[1]);
            break;

        default:
            break;
    }
} //<color_name>

static void cmd_del_color(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    if (argc != 2)
    {
        nrf_cli_error(p_cli, "%s: need a color name", argv[0]);
        return;
    }

    if (data_color_cache_delete(argv[1]) == DATA_COLOR_CACHE_ERROR_NOT_FOUND)
    {
        nrf_cli_error(p_cli, "%s: color not found", argv[0]);
        return;
    }

} //<color_name>

static void cmd_apply_color(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    if (argc != 2)
    {
        nrf_cli_error(p_cli, "%s: need a color name", argv[0]);
        return;
    }

    utils_color_hsv_t hsv_color;
    if (data_color_cache_get_from_list(argv[1], &hsv_color) == DATA_COLOR_CACHE_ERROR_NOT_FOUND)
    {
        nrf_cli_error(p_cli, "%s: color not found", argv[0]);
        return;
    }
    
    utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(&hsv_color);
    brd_led_ctrl_set_rgb(&rgb_color);
    nrf_cli_print(p_cli, "Color applied");
} //<color_name>

static void cmd_list_colors(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    size_t                     colors_count = data_color_cache_get_count();
    data_color_cache_k_v_pair *colors       = data_color_cache_get_list();

    for (size_t i = 0; i < colors_count; i++)
    {
        utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(&colors[i].hsv);
        nrf_cli_print(p_cli, "%d) %s:", i + 1, colors[i].name);
        nrf_cli_print(p_cli, "   - RGB: %3d %3d %3d", rgb_color.red, rgb_color.green, rgb_color.blue);
        nrf_cli_print(p_cli, "   - HSV: %3d %3d %3d", colors[i].hsv.hue, colors[i].hsv.saturation, colors[i].hsv.value);
    }
}

static void cmd_help(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    if (nrf_cli_help_requested(p_cli))
    {
        nrf_cli_help_print(p_cli, NULL, 0);
        return;
    }

    nrf_cli_print(p_cli, "Command list:");
    nrf_cli_print(p_cli, "  RGB <red> <green> <blue>: Set RGB color");
    nrf_cli_print(p_cli, "  HSV <hue> <saturation> <value>: Set HSV color");
    nrf_cli_print(p_cli, "  help: Print all commands");
}

/**
 * @brief Command set array
 * */
NRF_CLI_CMD_REGISTER(RGB, NULL, "Set RGB color", cmd_rgb);
NRF_CLI_CMD_REGISTER(HSV, NULL, "Set HSV color", cmd_hsv);
NRF_CLI_CMD_REGISTER(help, NULL, "Print all commands", cmd_help);
NRF_CLI_CMD_REGISTER(add_rgb_color, NULL, "Set RGB color", cmd_add_rgb_color);
NRF_CLI_CMD_REGISTER(add_hsv_color, NULL, "Set RGB color", cmd_add_hsv_color);
NRF_CLI_CMD_REGISTER(add_current_color, NULL, "Set RGB color", cmd_add_current_color);
NRF_CLI_CMD_REGISTER(del_color, NULL, "Set RGB color", cmd_del_color);
NRF_CLI_CMD_REGISTER(apply_color, NULL, "Set RGB color", cmd_apply_color);
NRF_CLI_CMD_REGISTER(list_colors, NULL, "Set RGB color", cmd_list_colors);

#endif // ESTC_USB_CLI_ENABLED