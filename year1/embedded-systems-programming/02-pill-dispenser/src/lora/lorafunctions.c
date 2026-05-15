#include "lorafunctions.h"

static uart_inst_t *uart;

static void flush_uart_input(void) {
    while (uart_is_readable(uart)) {
        uart_getc(uart);
    }
}

static bool receive_msg(char *msg_in) {
    int i = 0;
    char ch = ' ';
    if (uart_is_readable_within_us(uart, LONGCH)) {
        while(uart_is_readable_within_us(uart, SHORTCH) && ch != '\n') {
            ch = uart_getc(uart);
            if (ch != '\n' && ch != '\r' && i < STRLEN-1) {
                msg_in[i++] = ch;
            }
        }
        msg_in[i] = '\0';
        return true;
    }
    return false;
}

static bool send_and_receive(char *msg_out, char *msg_in) {
    uart_puts(uart, msg_out);
    return receive_msg(msg_in);
}

static void id_parcer(char *message) {
    char *token = strtok(message, " ");
    token = strtok(NULL, " ");
    token = strtok(NULL, " ");

    char ch = token[0];
    int i = 1;
    int j = 0;
    while (ch != '\0') {
        if (isdigit(ch) || isalpha(ch)) {
            message[j++] = ch;
        }
        ch = token[i++];
    }
    message[j] = '\0';
    strlwr(message);
}

static bool check_lora_ok(void) {
    char message[STRLEN];
    send_and_receive("+AT\r\n", message);
    return (strcmp(message, "+AT: OK") == 0) ? true : false;
}

static void combine_msg(char *str1, char *str2) {
    if (strlen(str1) + strlen(str2) < STRLEN - 3) {
        strcat(str1, str2);
        strcat(str1, "\r\n");
    }
}

static bool lora_send_message(char *msg_out) {
    char message[STRLEN] = "AT+MSG=\"";

    if (strlen(message) + strlen(msg_out) + strlen("\"\r\n") >= STRLEN) {
        return false;
    }

    strcat(message, msg_out);
    strcat(message, "\"\r\n");

    uart_puts(uart, message);

    printf("Sent message: %s\n", message);

    return true;
}

//simple version of lora_send_message
void lora_msg(char *msg_out) {
    flush_uart_input();

    if (!lora_send_message(msg_out)) {
        printf("Failed to send message: %s\n", msg_out);
    }
}

static void str_to_upper(char *string) {
    for (int i = 0; i < strlen(string);i++) {
        string[i] = toupper(string[i]);
    }
}

bool lora_init_msgs(void) {
    uart = uart1;
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    uart_init(uart, DATARATE);

    printf("Attempting to connect to lora...\n");
    if (!check_lora_ok()) {
        printf("Failed to connect to lora module!\n");
        return false;
    }

    char message[STRLEN];
    send_and_receive("AT+MODE=LWOTAA\r\n", message);
    char appkey_msg[STRLEN] = "AT+KEY=APPKEY,";
    combine_msg(appkey_msg, APPKEY);
    send_and_receive(appkey_msg, message);
    send_and_receive("AT+CLASS=A\r\n", message);
    send_and_receive("AT+PORT=8\r\n", message);
    send_and_receive("AT+DR=5\r\n", message);

    for (int attempt = 0; attempt < TRIES; attempt++) {
        send_and_receive("AT+JOIN\r\n", message);

        if (strstr(message, "Done") != NULL) {
            printf("Lora connected!\n");

            return true;
        }

        for (int poll = 0; poll < POLL; poll++) {
            if (receive_msg(message)) {
                if (strstr(message, "Done") != NULL) {
                    printf("Lora connected!\n");
                    return true;
                }
            }
            sleep_ms(10);
        }
    }

    printf("Failed to join lora network!\n");
    return false;
}
