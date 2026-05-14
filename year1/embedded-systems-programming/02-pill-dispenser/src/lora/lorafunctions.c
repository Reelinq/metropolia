#include "lorafunctions.h"

static uart_inst_t *uart;

static bool receive_msg(char *msg_in) {
    int i = 0;
    char ch = ' ';
    if (uart_is_readable_within_us(uart, LONGCH)) {
        while(uart_is_readable_within_us(uart, SHORTCH) && ch != '\n') {
            char ch = uart_getc(uart);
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
    printf("%s\n", message);
    return (strcmp(message, "+AT: OK") == 0) ? true : false;
}

static void combine_msg(char *str1, char *str2) {
    if (strlen(str1) + strlen(str2) < STRLEN - 3) {
        strcat(str1, str2);
        strcat(str1, "\r\n");
    }
}

static bool lora_send_message(char *msg_out, bool calibrated) {
    if (calibrated && check_lora_ok()) {
        char message[STRLEN] = "AT+MSG=";
        combine_msg(message, msg_out);
        uart_puts(uart, message);
        return true;
    }
    return false;
}

//simple version of lora_send_message
void lora_msg(char *msg_out) {
    if (!lora_send_message(msg_out, true)) {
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

    printf("Reached lora_init_msg\n");
    if (!check_lora_ok()) {return false;}
    char message[STRLEN];
    send_and_receive("AT+MODE=LWOTAA\r\n", message);
    printf("%s\n", message);
    char appkey_msg[STRLEN] = "AT+KEY=APPKEY,";
    combine_msg(appkey_msg, APPKEY);
    send_and_receive(appkey_msg, message);
    printf("%s\n", message);
    send_and_receive("AT+CLASS=A\r\n", message);
    printf("%s\n", message);
    send_and_receive("AT+PORT=8\r\n", message);
    printf("%s\n", message);
    send_and_receive("AT+DR=5\r\n", message);
    printf("%s\n", message);
    int i = 0;
    int j = 0;
    do {
        send_and_receive("AT+JOIN\r\n", message);
        j = 0;
        do {
            receive_msg(message);
            printf("%s\n", message);
            sleep_ms(10);
            j++;
        } while (strstr(message, "Done") == NULL && j < 20);
        i++;
    } while (strstr(message, "failed") != NULL && i < 5);
    if (i >= 5 || j >= 20) {
        return false;
    }
    printf("Lora connected!\n");
    return true;
}
