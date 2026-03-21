#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>

char const HELP[] =
    "Usage: tbuf [-o OUT][-a (append)][-b BLEN] COMMAND..." "\n"
    ""                                                      "\n"
    "Bufers the output of a command and writes it to a file or stdout on success." "\n"
    ;

#define errorf(FMT, ...)     fprintf(stderr, "tbuf: error: " FMT "\n", ##__VA_ARGS__)
#define errorf_sys(FMT, ...) fprintf(stderr, "tbuf: error: " FMT ": %s", ##__VA_ARGS__, strerror(errno))

int
main(int _argc, char *_argv[])
{
	int         opt, e;
	int         p[2] = { -1 , -1 };
	pid_t       pid = -1;
	FILE       *fp_in = NULL, *fp_mem = NULL, *fp_out = NULL;
	char const *out = NULL;
	char const *mode = "wb";
	char       *buf = NULL;
	size_t      buflen = 0;
	size_t      blocklen = 4096;
	char       *block = NULL;
	int         status;
	size_t      len;
	int         ret = 1;

	if (_argc == 1 || !strcmp(_argv[1], "-h") || !strcmp(_argv[1], "--help")) {
		fputs(HELP, stdout);
		return 0;
	}

	while ((opt = getopt (_argc, _argv, "o:b:a")) != -1) {
		switch (opt) {
		case 'o': out = optarg; break;
		case 'b': blocklen = strtoul(optarg, NULL, 0); break;
		case 'a': mode = "ab"; break;
		case '?':
		default:
			return 1;
		}
	}
	if (!_argv[optind]) {
		errorf("Missing command.");
		return 1;
	}

	block = malloc(blocklen);
	if (!block/*err*/) { errorf_sys("malloc"); goto cleanup; }

	e = pipe(p);
	if (e==-1/*err*/) { errorf_sys("pipe"); goto cleanup; }

	pid = fork();
	if (pid==-1/*err*/) { errorf_sys("fork"); goto cleanup; }

	if (!pid) {
		dup2(p[1], STDOUT_FILENO);
		close(p[0]);
		close(p[1]);
		execvp(_argv[optind], _argv + optind);
		errorf_sys("execvp");
		_exit(1);
	}
	close(p[1]);
	p[1] = -1;

	fp_in = fdopen(p[0], "rb");
	if (!fp_in/*err*/) { errorf_sys("fdopen"); goto cleanup; }
	p[0] = -1;

	fp_mem = open_memstream(&buf, &buflen);
	if (!fp_mem/*err*/) { errorf_sys("open_memstream"); goto cleanup; }

	while (1) {
		size_t n = fread(block, 1, sizeof(block), fp_in);
		if (n==0) {
			if (feof(fp_in)) break;
			errorf_sys("fread");
			goto cleanup;
		}
		if (fwrite(block, 1, n, fp_mem) != n) {
			errorf_sys("fwrite");
			goto cleanup;
		}
	}
	fflush(fp_mem);
	fclose(fp_mem);
	fclose(fp_in);
	fp_mem = fp_in = NULL;

	waitpid(pid, &status, 0);
	pid = -1;
	e = (!WIFEXITED(status) || WEXITSTATUS(status) != 0);
	if (e/*err*/) { ret = WEXITSTATUS(status); goto cleanup; }

	fp_out = (out)?fopen(out, mode):stdout;
	if (!fp_out/*err*/) { errorf_sys("fopen"); goto cleanup; }
	len = fwrite(buf, 1, buflen, fp_out);
	if (len != buflen/*err*/) { errorf_sys("fwrite"); goto cleanup; }
	if (out) fclose(fp_out);
	fp_out = NULL;

	ret = 0;
	cleanup:
	if (p[0] != -1) close(p[0]);
	if (p[1] != -1) close(p[1]);
	if (pid != -1) {
		kill(pid, SIGKILL);
		waitpid(pid, NULL, 0);
	}
	if (fp_in) fclose(fp_in);
	if (fp_mem) fclose(fp_mem);
	if (fp_out) fclose(fp_out);
	if (buf) free(buf);
	if (block) free(block);
	return ret;
}
