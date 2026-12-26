#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "libasm.h"

/*
** Chaque test compare ft_xxx a la fonction de la libc dans les memes
** conditions : valeur de retour ET errno.
** Build partiel tant que tout n'est pas ecrit :
**   -DSKIP_STRLEN -DSKIP_STRCMP -DSKIP_STRCPY -DSKIP_STRDUP
**   -DSKIP_WRITE -DSKIP_READ
*/

static int	g_total = 0;
static int	g_failed = 0;

__attribute__((unused))
static void	check(int ok, const char *name)
{
	g_total++;
	if (!ok)
		g_failed++;
	printf("%s %s\n", ok ? C_GREEN "[ OK ]" C_RESET : C_RED "[ KO ]" C_RESET, name);
}

__attribute__((unused))
static void	title(const char *name)
{
	printf("\n" C_BLUE "==== %s ====" C_RESET "\n", name);
}

__attribute__((unused))
static int	sign(int n)
{
	return ((n > 0) - (n < 0));
}

/* pointeur NULL que le compilateur ne peut pas voir a la compilation */
__attribute__((unused))
static void *volatile	g_null = NULL;

/* ------------------------------ ft_strlen ------------------------------ */

#ifndef SKIP_STRLEN

static void	test_strlen(void)
{
	const char	*tests[] = {"", "A", "Hello", "Hello World !", "tab\tnewline\n", "high\200\201\377"};
	char		big[5001];
	char		name[64];

	title("ft_strlen");
	for (size_t i = 0; i < sizeof(tests) / sizeof(*tests); i++)
	{
		snprintf(name, sizeof(name), "strlen, cas %zu", i + 1);
		check(ft_strlen(tests[i]) == strlen(tests[i]), name);
	}
	memset(big, 'x', sizeof(big) - 1);
	big[sizeof(big) - 1] = '\0';
	check(ft_strlen(big) == 5000, "strlen, string de 5000 chars");
}

#endif

/* ------------------------------ ft_strcmp ------------------------------ */

#ifndef SKIP_STRCMP

static void	test_strcmp(void)
{
	const char	*a[] = {"", "", "a", "Hello", "Hello", "Hello World", "abc", "test\200", "\377"};
	const char	*b[] = {"", "a", "", "Hello", "Hello World", "Hello", "ABC", "test", "\001"};
	char		name[64];

	title("ft_strcmp");
	for (size_t i = 0; i < sizeof(a) / sizeof(*a); i++)
	{
		snprintf(name, sizeof(name), "strcmp, cas %zu (meme signe que la libc)", i + 1);
		check(sign(ft_strcmp(a[i], b[i])) == sign(strcmp(a[i], b[i])), name);
	}
}

#endif

/* ------------------------------ ft_strcpy ------------------------------ */

#ifndef SKIP_STRCPY

static void	test_strcpy(void)
{
	const char	*tests[] = {"", "A", "Hello World", "une string un peu plus longue pour ft_strcpy", "high\200\201\377"};
	char		dst[128];
	char		*ret;
	char		name[64];

	title("ft_strcpy");
	for (size_t i = 0; i < sizeof(tests) / sizeof(*tests); i++)
	{
		size_t	len = strlen(tests[i]);

		memset(dst, '#', sizeof(dst));
		ret = ft_strcpy(dst, tests[i]);
		snprintf(name, sizeof(name), "strcpy, cas %zu : return value == dst", i + 1);
		check(ret == dst, name);
		snprintf(name, sizeof(name), "strcpy, cas %zu : contenu + null terminator", i + 1);
		check(memcmp(dst, tests[i], len + 1) == 0, name);
		snprintf(name, sizeof(name), "strcpy, cas %zu : rien d'ecrit apres le '\\0'", i + 1);
		check(dst[len + 1] == '#', name);
	}
}

#endif

/* ------------------------------ ft_strdup ------------------------------ */

#ifndef SKIP_STRDUP

static void	test_strdup(void)
{
	const char	*tests[] = {"", "Z", "Hello World", "une string un peu plus longue pour ft_strdup", "high\200\201\377"};
	char		big[5001];
	char		*dup;
	char		name[64];

	title("ft_strdup");
	for (size_t i = 0; i < sizeof(tests) / sizeof(*tests); i++)
	{
		dup = ft_strdup(tests[i]);
		snprintf(name, sizeof(name), "strdup, cas %zu : nouvelle adresse + meme contenu", i + 1);
		check(dup && dup != tests[i] && strcmp(dup, tests[i]) == 0, name);
		free(dup);
	}
	memset(big, 'y', sizeof(big) - 1);
	big[sizeof(big) - 1] = '\0';
	dup = ft_strdup(big);
	check(dup && strcmp(dup, big) == 0, "strdup, string de 5000 chars");
	free(dup);
}

#endif

/* ------------------------------ ft_write ------------------------------- */

#ifndef SKIP_WRITE

/* meme appel avec write puis ft_write : retour et errno doivent matcher */
static void	cmp_write(int fd, const void *buf, size_t n, const char *name)
{
	ssize_t	r_sys;
	ssize_t	r_ft;
	int		e_sys;
	int		e_ft;

	errno = 42;
	r_sys = write(fd, buf, n);
	e_sys = errno;
	errno = 42;
	r_ft = ft_write(fd, buf, n);
	e_ft = errno;
	if (r_sys != r_ft || e_sys != e_ft)
		printf("   write: ret=%zd errno=%d | ft_write: ret=%zd errno=%d\n", r_sys, e_sys, r_ft, e_ft);
	check(r_sys == r_ft && e_sys == e_ft, name);
}

static void	test_write(void)
{
	const char	msg[] = "Hello from ft_write!\n";
	char		back[64];
	int			p[2];
	int			closed;
	int			rdonly;

	title("ft_write");
	if (pipe(p) == -1)
		return (perror("pipe"));
	check(ft_write(p[1], msg, sizeof(msg) - 1) == (ssize_t)(sizeof(msg) - 1), "write dans un pipe : return value");
	check(read(p[0], back, sizeof(back)) == (ssize_t)(sizeof(msg) - 1)
		&& memcmp(back, msg, sizeof(msg) - 1) == 0, "write dans un pipe : bytes relus identiques");
	cmp_write(p[1], msg, 0, "write, count = 0 (errno intact)");
	cmp_write(p[1], g_null, 10, "write, buffer NULL (EFAULT)");
	cmp_write(-1, msg, 5, "write, fd = -1 (EBADF)");
	closed = dup(p[1]);
	close(closed);
	cmp_write(closed, msg, 5, "write, fd ferme (EBADF)");
	rdonly = open("Makefile", O_RDONLY);
	cmp_write(rdonly, msg, 5, "write, fd en read-only (EBADF)");
	close(rdonly);
	close(p[0]);
	close(p[1]);
}

#endif

/* ------------------------------- ft_read ------------------------------- */

#ifndef SKIP_READ

static void	cmp_read(int fd_sys, int fd_ft, void *buf, size_t n, const char *name)
{
	char	b_sys[64] = {0};
	char	b_ft[64] = {0};
	ssize_t	r_sys;
	ssize_t	r_ft;
	int		e_sys;
	int		e_ft;

	errno = 42;
	r_sys = read(fd_sys, buf ? b_sys : buf, n);
	e_sys = errno;
	errno = 42;
	r_ft = ft_read(fd_ft, buf ? b_ft : buf, n);
	e_ft = errno;
	if (r_sys != r_ft || e_sys != e_ft)
		printf("   read: ret=%zd errno=%d | ft_read: ret=%zd errno=%d\n", r_sys, e_sys, r_ft, e_ft);
	check(r_sys == r_ft && e_sys == e_ft && memcmp(b_sys, b_ft, sizeof(b_sys)) == 0, name);
}

static void	test_read(void)
{
	char	dummy[64];
	int		a;
	int		b;
	int		p[2];
	int		dir;

	title("ft_read");
	a = open("Makefile", O_RDONLY);
	b = open("Makefile", O_RDONLY);
	if (a == -1 || b == -1)
		return (perror("open Makefile"));
	cmp_read(a, b, dummy, 32, "read, 32 bytes d'un fichier");
	cmp_read(a, b, dummy, 0, "read, count = 0 (errno intact)");
	cmp_read(a, b, g_null, 10, "read, buffer NULL (EFAULT)");
	close(a);
	close(b);
	cmp_read(-1, -1, dummy, 10, "read, fd = -1 (EBADF)");
	cmp_read(a, b, dummy, 10, "read, fd ferme (EBADF)");
	if (pipe(p) == 0)
	{
		cmp_read(p[1], p[1], dummy, 10, "read, fd en write-only (EBADF)");
		close(p[0]);
		close(p[1]);
	}
	dir = open(".", O_RDONLY);
	cmp_read(dir, dir, dummy, 10, "read, fd d'un dossier (EISDIR)");
	close(dir);
	a = open("/dev/null", O_RDONLY);
	cmp_read(a, a, dummy, 10, "read, EOF immediat (/dev/null)");
	close(a);
}

#endif

/* -------------------------------- main --------------------------------- */

int	main(void)
{
#ifndef SKIP_STRLEN
	test_strlen();
#endif
#ifndef SKIP_STRCMP
	test_strcmp();
#endif
#ifndef SKIP_STRCPY
	test_strcpy();
#endif
#ifndef SKIP_STRDUP
	test_strdup();
#endif
#ifndef SKIP_WRITE
	test_write();
#endif
#ifndef SKIP_READ
	test_read();
#endif
	printf("\n%s%d/%d tests OK" C_RESET "\n", g_failed ? C_RED : C_GREEN, g_total - g_failed, g_total);
	return (g_failed != 0);
}
