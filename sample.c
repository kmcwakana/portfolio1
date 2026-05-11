#include <stdint.h>
#include <stdbool.h>

// スクーミー用のLEDとボタンのピン定義
// 実際のスクーミー環境に合わせて以下の定義を変更してください。
#define LED_PIN    0  // LED が接続されているピン番号
#define BUTTON_PIN 1  // ボタンが接続されているピン番号

// ハードウェア依存の関数は、スクーミーのライブラリやポート定義に合わせて実装してください。
static void init_hardware(void);
static bool button_pressed(void);
static void toggle_led(void);
static void delay_ms(uint32_t ms);

static bool led_state = false;
static bool last_button_state = false;

int main(void)
{
    // ハードウェア初期化
    init_hardware();

    // メインループ
    while (1) {
        bool pressed = button_pressed();

        // ボタンが離れていた状態から押された状態に変化したら
        if (pressed && !last_button_state) {
            toggle_led();
        }

        last_button_state = pressed;
        delay_ms(20);  // チャタリング対策とループ待ち
    }

    return 0;
}

static void init_hardware(void)
{
    // ここでLEDピンを出力、ボタンピンを入力に設定します。
    // 実際のスクーミー用APIやレジスタに置き換えてください。
    // 例: gpio_set_output(LED_PIN);
    //     gpio_set_input(BUTTON_PIN);
}

static bool button_pressed(void)
{
    // ここでボタンの状態を読み取ってください。
    // 押されたら true、押されていなければ false を返します。
    // 実際のスクーミー用APIに置き換えてください。
    // 例: return gpio_read(BUTTON_PIN) == 0;
    return false;
}

static void toggle_led(void)
{
    led_state = !led_state;
    // LED の状態を出力に反映します。
    // 実際のスクーミー用APIに置き換えてください。
    // 例: gpio_write(LED_PIN, led_state);
}

static void delay_ms(uint32_t ms)
{
    volatile uint32_t count;
    while (ms--) {
        count = 1000u;
        while (count--) {
            __asm__("nop");
        }
    }
}
