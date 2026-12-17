#if 1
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

    if (rgb_color.red > 255)
    {
        nrf_cli_error(p_cli, "Wrong value %d", rgb_color.red);
        return;
    }
    if (rgb_color.green > 255)
    {
        nrf_cli_error(p_cli, "Wrong value %d", rgb_color.green);
        return;
    }
    if (rgb_color.blue > 255)
    {
        nrf_cli_error(p_cli, "Wrong value %d", rgb_color.blue);
        return;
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

    if (hsv_color.hue > 360)
    {
        nrf_cli_error(p_cli, "Wrong value %d", hsv_color.hue);
        return;
    }
    if (hsv_color.saturation > 100)
    {
        nrf_cli_error(p_cli, "Wrong value %d", hsv_color.saturation);
        return;
    }
    if (hsv_color.value > 100)
    {
        nrf_cli_error(p_cli, "Wrong value %d", hsv_color.value);
        return;
    }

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

    if (rgb_color.red > 255)
    {
        nrf_cli_error(p_cli, "Wrong value %d", rgb_color.red);
        return;
    }
    if (rgb_color.green > 255)
    {
        nrf_cli_error(p_cli, "Wrong value %d", rgb_color.green);
        return;
    }
    if (rgb_color.blue > 255)
    {
        nrf_cli_error(p_cli, "Wrong value %d", rgb_color.blue);
        return;
    }
    utils_color_hsv_t hsv_color = utils_color_rgb_to_hsv(&rgb_color);

    process_add_color_ret_code(p_cli, argv[0], data_color_cache_add(argv[4], &hsv_color));
}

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

    if (hsv_color.hue > 360)
    {
        nrf_cli_error(p_cli, "Wrong value %d", hsv_color.hue);
        return;
    }
    if (hsv_color.saturation > 100)
    {
        nrf_cli_error(p_cli, "Wrong value %d", hsv_color.saturation);
        return;
    }
    if (hsv_color.value > 100)
    {
        nrf_cli_error(p_cli, "Wrong value %d", hsv_color.value);
        return;
    }

    process_add_color_ret_code(p_cli, argv[0], data_color_cache_add(argv[4], &hsv_color));
}

static void cmd_add_current_color(nrf_cli_t const *p_cli, size_t argc, char **argv)
{
    if (argc != 2)
    {
        nrf_cli_error(p_cli, "%s: need a color name", argv[0]);
        return;
    }

    process_add_color_ret_code(p_cli, argv[0], data_color_cache_add_current_to_list(argv[1]));
}

static void process_add_color_ret_code(nrf_cli_t const *p_cli, char *command, data_color_cache_ret_code_t code)
{
    switch (code)
    {
        case DATA_COLOR_CACHE_ERROR_FULL:
            nrf_cli_error(p_cli, "%s: color cache is full. You can use del_color <color_name>", command);
            break;

        case DATA_COLOR_CACHE_ERROR_NAME_TOO_LONG:
            nrf_cli_error(
                p_cli,
                "%s: color name is too long (max length: %d)",
                command,
                DATA_COLOR_MAX_NAME_STRING_LENGTH - 1
            );
            break;

        case DATA_COLOR_CACHE_ERROR_ALREADY_EXIST:
            nrf_cli_error(p_cli, "%s: color with this name was already in list", command);
            break;

        case DATA_COLOR_CACHE_SUCCESS:
            nrf_cli_print(p_cli, "Color added");
            break;

        default:
            break;
    }
}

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
}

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
}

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
    nrf_cli_print(p_cli, "  help: Print all commands");
    nrf_cli_print(p_cli, "  RGB <red> <green> <blue>: Set RGB color");
    nrf_cli_print(p_cli, "  HSV <hue> <saturation> <value>: Set HSV color");
    nrf_cli_print(p_cli, "  add_rgb_color <red> <green> <blue> <color_name>: Add RGB color to list");
    nrf_cli_print(p_cli, "  add_hsv_color <hue> <saturation> <value> <color_name>: Add HSV color to list");
    nrf_cli_print(p_cli, "  add_current_color <color_name>: Add current color to list");
    nrf_cli_print(p_cli, "  del_color <color_name>: Delete color from list");
    nrf_cli_print(p_cli, "  apply_color <color_name>: Apply color to LED");
    nrf_cli_print(p_cli, "  list_colors: Print color list");
}

/**
 * @brief Command set array
 * */
NRF_CLI_CMD_REGISTER(help, NULL, "Print all commands", cmd_help);
NRF_CLI_CMD_REGISTER(RGB, NULL, "Set RGB color", cmd_rgb);
NRF_CLI_CMD_REGISTER(HSV, NULL, "Set HSV color", cmd_hsv);
NRF_CLI_CMD_REGISTER(add_rgb_color, NULL, "Add RGB color to list", cmd_add_rgb_color);
NRF_CLI_CMD_REGISTER(add_hsv_color, NULL, "Add HSV color to list", cmd_add_hsv_color);
NRF_CLI_CMD_REGISTER(add_current_color, NULL, "Add current color to list", cmd_add_current_color);
NRF_CLI_CMD_REGISTER(del_color, NULL, "Delete color from list", cmd_del_color);
NRF_CLI_CMD_REGISTER(apply_color, NULL, "Apply color to LED", cmd_apply_color);
NRF_CLI_CMD_REGISTER(list_colors, NULL, "Print color list", cmd_list_colors);

#endif // ESTC_USB_CLI_ENABLED