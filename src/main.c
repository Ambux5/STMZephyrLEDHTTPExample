#include <zephyr/kernel.h>
#include <zephyr/net/socket.h>
#include <zephyr/drivers/gpio.h>
#include <string.h>

#define PORT 80
#define LED0_NODE DT_ALIAS(led0)

// Get LED pin from device tree
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

// HTML response page with embedded CSS for web interface
static const char *html_page =
"HTTP/1.1 200 OK\r\n"
"Content-Type: text/html\r\n\r\n"
"<html><body>"
"<h1>STM32H723 LED Control</h1>"
"<form action=\"/on\" method=\"get\">"
"<button type=\"submit\">LED ON</button>"
"</form>"
"<br>"
"<form action=\"/off\" method=\"get\">"
"<button type=\"submit\">LED OFF</button>"
"</form>"
"</body></html>";

int main(void)
{
    // Check if LED device is ready
    if (!device_is_ready(led.port)) {
        return 0;
    }

    // Configure LED pin as digital output (initially off)
    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

    // Create TCP socket
    int server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    // Configure server address structure
    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),           // Listen on port 80
        .sin_addr.s_addr = INADDR_ANY      // Accept connections on any interface
    };

    // Bind socket to address and port
    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    
    // Start listening for incoming connections (max 5 pending)
    listen(server, 5);

    // Main server loop - continuously accept and process client requests
    while (1) {
        // Accept incoming client connection
        int client = accept(server, NULL, NULL);
        if (client < 0) {
            continue;
        }

        // Receive HTTP request from client
        char buffer[512];
        int len = recv(client, buffer, sizeof(buffer)-1, 0);
        if (len > 0) {
            // Null-terminate the received data
            buffer[len] = 0;

            // Parse HTTP request and control LED accordingly
            if (strstr(buffer, "GET /on") != NULL) {
                gpio_pin_set_dt(&led, 1);  // Turn LED ON
            }

            if (strstr(buffer, "GET /off") != NULL) {
                gpio_pin_set_dt(&led, 0);  // Turn LED OFF
            }

            // Send HTML response to client
            send(client, html_page, strlen(html_page), 0);
        }

        // Close client socket
        close(client);
    }

    return 0;
}
