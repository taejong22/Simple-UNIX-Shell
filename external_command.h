/*
 외부 명령어를 구현하는 함수 정의
 */

#ifndef EXTERNAL_COMMAND_H
#define EXTERNAL_COMMAND_H

// 원본 파일의 내용을 읽어 대상 경로에 새로운 파일로 복사
int cmd_cp(int argc, char *argv[]);

// 지정된 파일 삭제
int cmd_rm(int argc, char *argv[]);

// 파일이나 디렉토리의 경로(이름)를 변경하거나 다른 위치로 이동
int cmd_mv(int argc, char *argv[]);

// 하나 이상의 파일 내용을 순차적으로 읽어 출력
int cmd_cat(int argc, char *argv[]);

// 파일 내에서 특정 패턴(문자열)이 포함된 줄을 검색하여 출력
int cmd_grep(int argc, char *argv[]);

// 지정된 디렉토리 내의 파일 및 하위 디렉토리 목록을 읽어 출력
int cmd_ls(int argc, char *argv[]);

// 현재 작업 디렉토리의 절대 경로를 가져와 출력
int cmd_pwd(int argc, char *argv[]);

// 정된 경로와 접근 권한으로 새로운 디렉토리를 생성
int cmd_mkdir(int argc, char *argv[]);

//  비어 있는 지정된 디렉토리를 삭제
int cmd_rmdir(int argc, char *argv[]);

// 원본 파일에 대한 하드 링크 또는 심볼릭 링크를 생성
int cmd_ln(int argc, char *argv[]);

// 화면 지우기
int cmd_clear(int argc, char *argv[]);

// 문자열이나 변수 값을 화면에 출력
int cmd_echo(int argc, char *argv[]);

// 지정된 시간 동안 프로세스를 일시 중지
int cmd_sleep(int argc, char* argv[]);

// 현재 사용자의 로그인 이름을 출력
int cmd_whoami(int argc, char *argv[]);

// 현재 시스템의 호스트 이름을 출력
int cmd_hostname(int argc, char *argv[]);

#endif // EXTERNAL_COMMAND_H