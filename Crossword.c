#include <stdio.h>
#include <string.h>
#include <Windows.h>

#define CROSSWORD_WORDS 8
#define MAX_STRING_LENGTH 8

// Game datas
char* crosswordDataMessages[CROSSWORD_WORDS][2] =
{
	{ "a8~b8. 태양계에서 가장 큰 행성의 이름.", "목성" },
	{ "b8~b7. 음악은 사람의 목소리로 나타내는 ???과 악기로 나타내는 기악으로 크게 나눌 수 있다.", "성악" },
	{ "c6~d6. 두 물체의 접촉면에서 발생하는 상호 움직임을 저지하려는 현상", "마찰"},
	{ "c6~c4. 마술을 하는 사람.", "마술사" },
	{ "c4~g4. 날고 있는 비행기를 정확히 겨냥하기 위하여 쓰는 조준기. 레이더, 증폭기, 계산기, 조준 장치 따위로 이루어져 있다.", "사격조준기" },
	{ "e4~e2. 조각할 때에 쓰는 판.", "조각판" },
	{ "f8~h8. 대한민국의 공용어.", "한국어" },
	{ "f8~f6. 형태, 성질, 동작 따위가 서로 같은 것.", "한가지" }
};

char* crosswordBoard[CROSSWORD_WORDS] =
{
	"목성      한국어",
	"  악      가",
	"    마찰  지",
	"    술",
	"    사격조준기",
	"        각",
	"        판",
	""
};

int passBoard[CROSSWORD_WORDS][CROSSWORD_WORDS] = { 0, };

// Game functions
void Init();
void Update();

void DrawBoard();
void PrintMessages();

char* Check(const char* word);
void SetWordInBoard(const char* data, const char* word);

int main(void)
{
	Init();
	
	while (1)
	{
		Update();
		Sleep(16);
	}
	
	return 0;
}

void Init()
{
	// Setup console
	system("title Crossword");
	system("mode con cols=80 lines=20");
	
	// Hide console cursor
	CONSOLE_CURSOR_INFO consoleCursorInfo;
	
	consoleCursorInfo.bVisible = 0;
	consoleCursorInfo.dwSize = 1;
	
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &consoleCursorInfo);
}

void Update()
{
	system("cls");
	DrawBoard();
	PrintMessages();
	
	char input[MAX_STRING_LENGTH];
	
	scanf("%s", input);
	
	char* result = Check(input);
	
	// 정답을 맞추면 보드에 집어넣기. 
	if (result != NULL)
	{
		SetWordInBoard(result, input);
	}
}

void DrawBoard()
{
	int i, j;
	
	for (i = 0; i < CROSSWORD_WORDS; i++)
	{
		printf("%d ", CROSSWORD_WORDS - i);
		
		for (j = 0; j < strlen(crosswordBoard[i]); j++)
		{
			printf("%c", passBoard[i][j] ? crosswordBoard[i][j] : ' ');
		}
		
		putchar('\n');
	}
	
	printf("  ");
	
	for (i = 0; i < CROSSWORD_WORDS; i++)
	{
		printf("%c ", i + 97);
	}
	
	putchar('\n');
}

void PrintMessages()
{
	int i;
	
	for (i = 0; i < CROSSWORD_WORDS; i++)
	{
		printf("%s\n", crosswordDataMessages[i][0]);
	}
}

// word가 십자말풀이 데이터에 들어가 있으면 i + 1(1 ~ 8), 아니면 0을 반환. 
char* Check(const char* word)
{
	int i;
	
	for (i = 0; i < CROSSWORD_WORDS; i++)
	{
		if (strcmp(word, crosswordDataMessages[i][1]) == 0)
		{
			return crosswordDataMessages[i][0];
		}
	}
	
	return NULL;
}

void SetWordInBoard(const char* data, const char* word)
{
	int i;
	char str[MAX_STRING_LENGTH];
	
	for (i = 0; i < MAX_STRING_LENGTH; i++)
	{
		str[i] = data[i];
	}
	
	char* ptr = strtok(str, "~");
	int x = ptr[0] - 97;
	int y = CROSSWORD_WORDS - (ptr[1] - 48);
	
	for (i = 0; i < strlen(word); i++)
	{
		passBoard[y][x + i] = 1;
	}
}
