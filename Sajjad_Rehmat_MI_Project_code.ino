//Group Members: 
//Sajjad Akbar Khan - 2023634
//Rehmat Ali - 2023609
//Microprocessor & Interfacing - Semester Project 2025
// =========== LCD PIN DEFINITIONS =================
#define RS 13
#define EN 12
#define D4 11
#define D5 10
#define D6 9
#define D7 8

// =========== BUTTON PINS =================
#define S1 7
#define S2 6
#define S3 5
#define S4 4
#define S5 3

// ================= VOTE VARIABLES =================
int vote1 = 0;
int vote2 = 0;
int vote3 = 0;
int vote4 = 0;

// ================= FUNCTION DECLARATIONS =================
void lcdInit();
void lcdCommand(unsigned char cmd);
void lcdData(unsigned char data);
void lcdSend4Bit(unsigned char data);
void lcdPulse();
void lcdPrint(const char *str);
void lcdPrintNumber(int num);
void lcdClear();
void lcdSetCursor(unsigned char row, unsigned char col);

// ================= SETUP =================
void setup()
{
  pinMode(RS, OUTPUT);
  pinMode(EN, OUTPUT);
  pinMode(D4, OUTPUT);
  pinMode(D5, OUTPUT);
  pinMode(D6, OUTPUT);
  pinMode(D7, OUTPUT);

  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  digitalWrite(S1, HIGH);
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  digitalWrite(S4, HIGH);
  digitalWrite(S5, HIGH);

  lcdInit();

  lcdPrint(" MI Project ");
  lcdSetCursor(1, 0);
  lcdPrint(" 609 and 634");
  delay(4000);

  lcdClear();
  lcdPrint(" Electronic ");
  lcdSetCursor(1, 0);
  lcdPrint(" Voting Machine ");
  delay(4000);

  lcdClear();
}

// ================= LOOP =================
void loop()
{
  // Display candidates
  lcdSetCursor(0, 1);  lcdData('A');
  lcdSetCursor(0, 5);  lcdData('B');
  lcdSetCursor(0, 9);  lcdData('C');
  lcdSetCursor(0, 13); lcdData('D');

  // Display votes
  lcdSetCursor(1, 1);  lcdPrintNumber(vote1);
  lcdSetCursor(1, 5);  lcdPrintNumber(vote2);
  lcdSetCursor(1, 9);  lcdPrintNumber(vote3);
  lcdSetCursor(1, 13); lcdPrintNumber(vote4);

  // Voting buttons
  if (digitalRead(S1) == 0)
  {
    vote1++;
    delay(200);
    while (digitalRead(S1) == 0);
    lcdClear();
  }

  if (digitalRead(S2) == 0)
  {
    vote2++;
    delay(200);
    while (digitalRead(S2) == 0);
    lcdClear();
  }

  if (digitalRead(S3) == 0)
  {
    vote3++;
    delay(200);
    while (digitalRead(S3) == 0);
    lcdClear();
  }

  if (digitalRead(S4) == 0)
  {
    vote4++;
    delay(200);
    while (digitalRead(S4) == 0);
    lcdClear();
  }

  // Result button
  if (digitalRead(S5) == 0)
  {
    int total = vote1 + vote2 + vote3 + vote4;
    lcdClear();

    if (total == 0)
      lcdPrint("No Voting...");
    else if (vote1 > vote2 && vote1 > vote3 && vote1 > vote4)
      lcdPrint("A is Winner");
    else if (vote2 > vote1 && vote2 > vote3 && vote2 > vote4)
      lcdPrint("B is Winner");
    else if (vote3 > vote1 && vote3 > vote2 && vote3 > vote4)
      lcdPrint("C is Winner");
    else if (vote4 > vote1 && vote4 > vote2 && vote4 > vote3)
      lcdPrint("D is Winner");
    else
      lcdPrint("Tie / No Result");

    delay(3000);
    vote1 = vote2 = vote3 = vote4 = 0;
    lcdClear();
  }
}

// ================= LCD FUNCTIONS =================
void lcdInit()
{
  delay(20);
  lcdCommand(0x02);  // 4-bit mode
  lcdCommand(0x28);  // 2 line, 5x7 matrix
  lcdCommand(0x0C);  // Display ON, cursor OFF
  lcdCommand(0x06);  // Auto increment cursor
  lcdCommand(0x01);  // Clear display
}

void lcdCommand(unsigned char cmd)
{
  digitalWrite(RS, LOW);
  lcdSend4Bit(cmd >> 4);
  lcdSend4Bit(cmd & 0x0F);
  delay(2);
}

void lcdData(unsigned char data)
{
  digitalWrite(RS, HIGH);
  lcdSend4Bit(data >> 4);
  lcdSend4Bit(data & 0x0F);
  delay(2);
}

void lcdSend4Bit(unsigned char data)
{
  digitalWrite(D4, (data & 0x01));
  digitalWrite(D5, (data & 0x02));
  digitalWrite(D6, (data & 0x04));
  digitalWrite(D7, (data & 0x08));
  lcdPulse();
}

void lcdPulse()
{
  digitalWrite(EN, HIGH);
  delayMicroseconds(1);
  digitalWrite(EN, LOW);
}

void lcdPrint(const char *str)
{
  while (*str)
    lcdData(*str++);
}

void lcdPrintNumber(int num)
{
  if (num == 0)
  {
    lcdData('0');
    return;
  }

  char buf[6];
  int i = 0;

  while (num > 0)
  {
    buf[i++] = (num % 10) + '0';
    num /= 10;
  }

  for (int j = i - 1; j >= 0; j--)
    lcdData(buf[j]);
}

void lcdClear()
{
  lcdCommand(0x01);
  delay(2);
}

void lcdSetCursor(unsigned char row, unsigned char col)
{
  unsigned char address[] = {0x80, 0xC0};
  lcdCommand(address[row] + col);
}