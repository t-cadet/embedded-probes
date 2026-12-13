#include "stm32g0xx_hal.h"

#define MORSE_UNIT 250

#define LED_PIN  GPIO_PIN_5
#define LED_PORT GPIOA

void SysTick_Handler(void) { HAL_IncTick(); }

void LED_Set(int t, GPIO_PinState state) {
  HAL_GPIO_WritePin(LED_PORT, LED_PIN, state);
  HAL_Delay(t*MORSE_UNIT);
}

#define LED_On(t)  LED_Set((t), GPIO_PIN_SET)
#define LED_Off(t) LED_Set((t), GPIO_PIN_RESET)

#define Dot()         LED_On(1)
#define Dash()        LED_On(3)

#define CodeSpace()   LED_Off(1)
#define LetterSpace() LED_Off(3)
#define WordSpace()   LED_Off(7)

int IsLetter(char c) {
  return (c >= 'A' && c <= 'Z') ||
         (c >= 'a' && c <= 'z');
}

void MorseCode(char c) {
  switch (c) {
    case '.': Dot();  break;
    case '-': Dash(); break;
    default: break;
  }
}

void MorseLetter(char c) {
  const char* code = "";
  switch (c) {
    case 'A': case 'a': code = ".-";   break;
    case 'B': case 'b': code = "-..."; break;
    case 'C': case 'c': code = "-.-."; break;
    case 'D': case 'd': code = "-..";  break;
    case 'E': case 'e': code = ".";    break;
    case 'F': case 'f': code = "..-."; break;
    case 'G': case 'g': code = "--.";  break;
    case 'H': case 'h': code = "...."; break;
    case 'I': case 'i': code = "..";   break;
    case 'J': case 'j': code = ".---"; break;
    case 'K': case 'k': code = "-.-";  break;
    case 'L': case 'l': code = ".-.."; break;
    case 'M': case 'm': code = "--";   break;
    case 'N': case 'n': code = "-.";   break;
    case 'O': case 'o': code = "---";  break;
    case 'P': case 'p': code = ".--."; break;
    case 'Q': case 'q': code = "--.-"; break;
    case 'R': case 'r': code = ".-.";  break;
    case 'S': case 's': code = "...";  break;
    case 'T': case 't': code = "-";    break;
    case 'U': case 'u': code = "..-";  break;
    case 'V': case 'v': code = "...-"; break;
    case 'W': case 'w': code = ".--";  break;
    case 'X': case 'x': code = "-..-"; break;
    case 'Y': case 'y': code = "-.--"; break;
    case 'Z': case 'z': code = "--.."; break;
    default: WordSpace(); break;
  }
  for (; *code; ++code) {
    MorseCode(*code);
    if (code[1]) CodeSpace();
  }
}

void Morse(const char* message) {
  for (; *message; ++message) {
    MorseLetter(*message);
    if (*message != ' ' && IsLetter(message[1])) LetterSpace();
  }
}

int main(void) {
  HAL_Init();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  GPIO_InitTypeDef gpio = {0};
  gpio.Pin   = LED_PIN;
  gpio.Mode  = GPIO_MODE_OUTPUT_PP;
  gpio.Pull  = GPIO_NOPULL;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(LED_PORT, &gpio);

  for (;;) {
    LED_Off(5);
    Morse("Hello, Embedded World!");
    LED_Off(5);
  }
}
