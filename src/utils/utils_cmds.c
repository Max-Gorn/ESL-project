#include "utils_cmds.h"

#if ESTC_USB_CLI_ENABLED
#include <ctype.h>

#include "nrf_cli.h"

#include "brd_led_ctrl.h"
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

    utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(cmd_hsv_color);

    if (argc == 1)
    {
        nrf_cli_fprintf(p_cli, NRF_CLI_VT100_COLOR_RED, "R: ");
        nrf_cli_print(p_cli, "%d ", rgb_color.red);
        nrf_cli_fprintf(p_cli, NRF_CLI_VT100_COLOR_GREEN, "G: ");
        nrf_cli_print(p_cli, "%d ", rgb_color.green);
        nrf_cli_fprintf(p_cli, NRF_CLI_VT100_COLOR_BLUE, "B: ");
        nrf_cli_print(p_cli, "%d ", rgb_color.blue);
        return;
    }

    for (size_t i = 1; i < argc; i++)
    {
        S if (!strcmp(argv[i], "-R") || !strcmp(argv[i], "--red"))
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

    *cmd_hsv_color = utils_color_rgb_to_hsv(&rgb_color);

    /* subcommands have their own handlers and they are not processed here */
    // nrf_cli_error(p_cli, "%s: unknown parameter: %s", argv[0], argv[1]);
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

    if (argc == 1)
    {
        nrf_cli_print(
            p_cli,
            "H: %d\nS: %d\nV: %d",
            cmd_hsv_color->hue,
            cmd_hsv_color->saturation,
            cmd_hsv_color->value
        );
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
            cmd_hsv_color->hue = (uint16_t)strtoul(argv[i], NULL, 0);
        }
        else if (!strcmp(argv[i], "-S") || !strcmp(argv[i], "--saturation"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            cmd_hsv_color->saturation = (uint8_t)strtoul(argv[i], NULL, 0);
        }
        else if (!strcmp(argv[i], "-V") || !strcmp(argv[i], "--value"))
        {
            if (++i >= argc)
            {
                nrf_cli_error(p_cli, "Missing value for %s", argv[i - 1]);
                return;
            }
            cmd_hsv_color->value = (uint8_t)strtoul(argv[i], NULL, 0);
        }
        else
        {
            if (argc == 2)
            {
                cmd_hsv_color->hue = (uint16_t)strtoul(argv[1], NULL, 0);
            }

            if (argc == 3)
            {
                cmd_hsv_color->hue        = (uint16_t)strtoul(argv[1], NULL, 0);
                cmd_hsv_color->saturation = (uint8_t)strtoul(argv[2], NULL, 0);
            }

            if (argc == 4)
            {
                cmd_hsv_color->hue        = (uint16_t)strtoul(argv[1], NULL, 0);
                cmd_hsv_color->saturation = (uint8_t)strtoul(argv[2], NULL, 0);
                cmd_hsv_color->value      = (uint8_t)strtoul(argv[3], NULL, 0);
            }
            break;
        }
    }

    /* subcommands have their own handlers and they are not processed here */
    // nrf_cli_error(p_cli, "%s: unknown parameter: %s", argv[0], argv[1]);
    utils_color_rgb_t rgb_color = utils_color_hsv_to_rgb(cmd_hsv_color);
    brd_led_ctrl_set_rgb(&rgb_color);
    nrf_cli_print(
        p_cli,
        "Color set to H=%d S=%d V=%d",
        cmd_hsv_color->hue,
        cmd_hsv_color->saturation,
        cmd_hsv_color->value
    );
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

#endif