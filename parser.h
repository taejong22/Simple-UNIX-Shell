#ifndef PARSER_H
#define PARSER_H

#define MAX_ARGS 64     // 명령어 인자의 최대 개수
#define MAX_COMMANDS 64 // 한 번에 입력할 명령어 최대 개수
#include <stdbool.h>

// 사용자가 입력한 명령어의 실행 정보 관리
typedef struct {
    int argc;
    char* argv[MAX_ARGS];

    char* input_file;
    char* output_file;
} Command;

/**
 * 명령어 파싱 함수
 * 
 * cmd: 사용자가 입력한 명령어 전체 문자열의 시작 주소
 * argv: 전체 문자열을 분리한 결과를 저장할 포인터 배열
 */
int getargs(char *cmd, char **argv);

/**
 * 명령어 전처리 함수
 * 
 * 문자열 끝의 공백, 탭, 개행 문자 제거
 */
void trimEnd(char* cmd);

// 여러 명령어를 처리하기 위한 파싱
int parseCommands(int narg, char** argv, Command* parsed_commands);

// 문자열이 쉘 연산자인지 확인
bool isOperator(const char* token);
#endif // PARSER_H