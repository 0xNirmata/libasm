#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>

#include "libasm.h"

void	test_ft_read(void) {
	printf("\n" C_BLUE "=========================================================" C_RESET "\n");
	printf(C_WHITE "                    TESTS : ft_read                      " C_RESET "\n");
	printf(C_BLUE "=========================================================" C_RESET "\n");
	int		fd;
	char	buffer[32];
	ssize_t	ret;

	/* --------------------------------------------------------- */
	/* TEST 1 : Lecture normale                                  */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 1] Lecture normale (Makefile)" C_RESET "\n");
	fd = open("Makefile", O_RDONLY);
	if (fd == -1)
	{
		perror(C_RED "open" C_RESET);
		return ;
	}
	ret = ft_read(fd, buffer, sizeof(buffer));
	printf("-> Retour de ft_read : %ld\n", ret);
	if (ret >= 0)
	{
		buffer[ret < 32 ? ret : 31] = '\0';
		printf(C_YELLOW "--- Contenu lu ---" C_RESET "\n");
		write(1, buffer, ret);
		printf("\n" C_YELLOW "------------------" C_RESET "\n");
		printf(C_GREEN "[ OK ]" C_RESET " Lecture executee\n");
	}
	else
		printf(C_RED "[ KO ]" C_RESET " Erreur de lecture inattendue\n");
	close(fd);

	/* --------------------------------------------------------- */
	/* TEST 2 : FD invalide                                      */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 2] FD invalide (-1)" C_RESET "\n");
	ret = ft_read(-1, buffer, sizeof(buffer));
	printf("-> ft_read(-1) = %ld\n", ret);
	if (ret < 0)
		printf(C_GREEN "[ OK ]" C_RESET " Erreur detectee correctement !\n");
	else
		printf(C_RED "[ KO ]" C_RESET " ERREUR : ft_read aurait du echouer\n");

	/* --------------------------------------------------------- */
	/* TEST 3 : count = 0                                        */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 3] Count = 0" C_RESET "\n");
	fd = open("Makefile", O_RDONLY);
	if (fd == -1)
	{
		perror(C_RED "open" C_RESET);
		return ;
	}
	ret = ft_read(fd, buffer, 0);
	printf("-> ft_read(fd, buffer, 0) = %ld\n", ret);
	if (ret == 0)
		printf(C_GREEN "[ OK ]" C_RESET " Lecture de 0 octet conforme.\n");
	else
		printf(C_RED "[ KO ]" C_RESET " Resultat inattendu\n");
	close(fd);

	/* --------------------------------------------------------- */
	/* TEST 4 : buffer NULL                                      */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 4] Buffer NULL" C_RESET "\n");
	fd = open("Makefile", O_RDONLY);
	if (fd == -1)
	{
		perror(C_RED "open" C_RESET);
		return ;
	}
	ret = ft_read(fd, NULL, 10);
	printf("-> ft_read(fd, NULL, 10) = %ld\n", ret);
	if (ret < 0)
		printf(C_GREEN "[ OK ]" C_RESET " Erreur detectee correctement !\n");
	else
		printf(C_RED "[ KO ]" C_RESET " Resultat inattendu\n");
	close(fd);
}

void	test_ft_strlen(void) {
	printf("\n" C_BLUE "=========================================================" C_RESET "\n");
	printf(C_WHITE "                   TESTS : ft_strlen                     " C_RESET "\n");
	printf(C_BLUE "=========================================================" C_RESET "\n");

	char *tests[] = {"Hello", "", "A", "Bonjour le monde", "Hello World !"};
	long expected[] = {5, 0, 1, 16, 13};
	long res;

	for (int i = 0; i < 5; i++)
	{
		res = ft_strlen(tests[i]);
		printf("\n" C_CYAN "[TEST %d] Chaine : \"%s\"" C_RESET "\n", i + 1, tests[i]);
		printf("-> ft_strlen : %ld | Attendu : %ld\n", res, expected[i]);
		if (res == expected[i])
			printf(C_GREEN "[ OK ]" C_RESET " Valeurs identiques\n");
		else
			printf(C_RED "[ KO ]" C_RESET " Erreur de taille !\n");
	}
}

void	test_ft_strcmp(void) {
	printf("\n" C_BLUE "=========================================================" C_RESET "\n");
	printf(C_WHITE "                   TESTS : ft_strcmp                     " C_RESET "\n");
	printf(C_BLUE "=========================================================" C_RESET "\n");
	int		ret_ft;
	int		ret_sys;

	char *s1[] = {"Hello", "", "Hello", "Hello World", "abc", "test\200"};
	char *s2[] = {"Hello", "", "Hello World", "Hello", "ABC", "test\0"};
	char *desc[] = {
		"Chaines identiques",
		"Chaines vides",
		"s1 plus courte (inferieure)",
		"s1 plus longue (superieure)",
		"Difference de casse",
		"Caracteres speciaux / Extended ASCII"
	};

	for (int i = 0; i < 6; i++)
	{
		printf("\n" C_CYAN "[TEST %d] %s" C_RESET "\n", i + 1, desc[i]);
		ret_ft = ft_strcmp(s1[i], s2[i]);
		ret_sys = strcmp(s1[i], s2[i]);

		printf("-> ft_strcmp : %d\n", ret_ft);
		printf("-> strcmp    : %d\n", ret_sys);

		// Gestion stricte de l'égalité ou conformité du signe
		if (i < 2) // Pour les chaînes identiques (doit valoir 0)
		{
			if (ret_ft == ret_sys)
				printf(C_GREEN "[ OK ]" C_RESET " Resultats identiques (0)\n");
			else
				printf(C_RED "[ KO ]" C_RESET " Les resultats different !\n");
		}
		else // Pour les différences (on vérifie le signe)
		{
			if ((ret_ft < 0 && ret_sys < 0) || (ret_ft > 0 && ret_sys > 0))
				printf(C_GREEN "[ OK ]" C_RESET " Signe du resultat correct\n");
			else
				printf(C_RED "[ KO ]" C_RESET " Le signe differe !\n");
		}
	}
}

void	test_ft_write(void) {
	printf("\n" C_BLUE "=========================================================" C_RESET "\n");
	printf(C_WHITE "                    TESTS : ft_write                      " C_RESET "\n");
	printf(C_BLUE "=========================================================" C_RESET "\n");

	ssize_t	ret;
	char	*msg = "Hello from ft_write!\n";
	size_t	len = strlen(msg);

	/* --------------------------------------------------------- */
	/* TEST 1 : Écriture normale (stdout)                        */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 1] Ecriture normale (stdout)" C_RESET "\n");
	ret = ft_write(1, msg, len);
	printf("-> Retour de ft_write : %ld\n", ret);
	if (ret == (ssize_t)len)
		printf(C_GREEN "[ OK ]" C_RESET " Ecriture executee correctement\n");
	else
		printf(C_RED "[ KO ]" C_RESET " Nombre d'octets ecrits incorrect\n");

	/* --------------------------------------------------------- */
	/* TEST 2 : FD invalide                                      */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 2] FD invalide (-1)" C_RESET "\n");
	ret = ft_write(-1, msg, len);
	printf("-> ft_write(-1) = %ld\n", ret);
	if (ret < 0)
		printf(C_GREEN "[ OK ]" C_RESET " Erreur detectee correctement !\n");
	else
		printf(C_RED "[ KO ]" C_RESET " ERREUR : ft_write aurait du echouer\n");

	/* --------------------------------------------------------- */
	/* TEST 3 : count = 0                                        */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 3] Count = 0" C_RESET "\n");
	ret = ft_write(1, msg, 0);
	printf("-> ft_write(1, msg, 0) = %ld\n", ret);
	if (ret == 0)
		printf(C_GREEN "[ OK ]" C_RESET " Ecriture de 0 octet conforme.\n");
	else
		printf(C_RED "[ KO ]" C_RESET " Resultat inattendu\n");

	/* --------------------------------------------------------- */
	/* TEST 4 : buffer NULL                                      */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 4] Buffer NULL" C_RESET "\n");
	ret = ft_write(1, NULL, 10);
	printf("-> ft_write(1, NULL, 10) = %ld\n", ret);
	if (ret < 0)
		printf(C_GREEN "[ OK ]" C_RESET " Erreur detectee correctement !\n");
	else
		printf(C_RED "[ KO ]" C_RESET " Resultat inattendu\n");

	/* --------------------------------------------------------- */
	/* TEST 5 : Écriture dans un fichier                         */
	/* --------------------------------------------------------- */
	printf("\n" C_CYAN "[TEST 5] Ecriture dans un fichier" C_RESET "\n");
	int fd = open("test_write.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		perror(C_RED "open" C_RESET);
		return ;
	}
	ret = ft_write(fd, msg, len);
	printf("-> Retour de ft_write : %ld\n", ret);
	if (ret == (ssize_t)len)
		printf(C_GREEN "[ OK ]" C_RESET " Ecriture dans le fichier reussie\n");
	else
		printf(C_RED "[ KO ]" C_RESET " Echec de l'ecriture dans le fichier\n");
	close(fd);
}

// void	test_ft_strcpy(void) {
// 	printf("\n" C_BLUE "=========================================================" C_RESET "\n");
// 	printf(C_WHITE "                   TESTS : ft_strcpy                     " C_RESET "\n");
// 	printf(C_BLUE "=========================================================" C_RESET "\n");

// 	char	dest[64];
// 	char	*ret;
// 	char	*src;

// 	/* --------------------------------------------------------- */
// 	/* TEST 1 : Copie normale                                    */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 1] Copie normale" C_RESET "\n");
// 	src = "Hello World";
// 	memset(dest, 0, sizeof(dest));
// 	ret = ft_strcpy(dest, src);
// 	printf("-> Source : \"%s\"\n", src);
// 	printf("-> Dest   : \"%s\"\n", dest);
// 	printf("-> Retour : %p | Dest : %p\n", (void *)ret, (void *)dest);
// 	if (ret == dest && strcmp(dest, src) == 0)
// 		printf(C_GREEN "[ OK ]" C_RESET " Copie correcte + retour = dest\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur de copie ou de retour\n");

// 	/* --------------------------------------------------------- */
// 	/* TEST 2 : Chaine vide                                      */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 2] Chaine vide" C_RESET "\n");
// 	src = "";
// 	memset(dest, 'A', sizeof(dest));
// 	ret = ft_strcpy(dest, src);
// 	printf("-> Source : \"%s\"\n", src);
// 	printf("-> Dest   : \"%s\"\n", dest);
// 	if (ret == dest && dest[0] == '\0')
// 		printf(C_GREEN "[ OK ]" C_RESET " Copie de chaine vide correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur sur chaine vide\n");

// 	/* --------------------------------------------------------- */
// 	/* TEST 3 : Une seule lettre                                 */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 3] Une seule lettre" C_RESET "\n");
// 	src = "A";
// 	memset(dest, 0, sizeof(dest));
// 	ret = ft_strcpy(dest, src);
// 	printf("-> Source : \"%s\"\n", src);
// 	printf("-> Dest   : \"%s\"\n", dest);
// 	if (ret == dest && strcmp(dest, src) == 0)
// 		printf(C_GREEN "[ OK ]" C_RESET " Copie correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur de copie\n");

// 	/* --------------------------------------------------------- */
// 	/* TEST 4 : Chaine plus longue                               */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 4] Chaine plus longue" C_RESET "\n");
// 	src = "Bonjour le monde, ceci est un test de ft_strcpy !";
// 	memset(dest, 0, sizeof(dest));
// 	ret = ft_strcpy(dest, src);
// 	printf("-> Source : \"%s\"\n", src);
// 	printf("-> Dest   : \"%s\"\n", dest);
// 	if (ret == dest && strcmp(dest, src) == 0)
// 		printf(C_GREEN "[ OK ]" C_RESET " Copie correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur de copie\n");

// 	/* --------------------------------------------------------- */
// 	/* TEST 5 : Caracteres speciaux / Extended ASCII             */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 5] Caracteres speciaux" C_RESET "\n");
// 	src = "test\200\201\202";
// 	memset(dest, 0, sizeof(dest));
// 	ret = ft_strcpy(dest, src);
// 	printf("-> Comparaison memcmp : %d\n", memcmp(dest, src, 7));
// 	if (ret == dest && memcmp(dest, src, 7) == 0)
// 		printf(C_GREEN "[ OK ]" C_RESET " Copie des caracteres speciaux correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur sur caracteres speciaux\n");
// }

// void	test_ft_strdup(void) {
// 	printf("\n" C_BLUE "=========================================================" C_RESET "\n");
// 	printf(C_WHITE "                   TESTS : ft_strdup                     " C_RESET "\n");
// 	printf(C_BLUE "=========================================================" C_RESET "\n");

// 	char	*src;
// 	char	*dup;
// 	char	*sys_dup;

// 	/* --------------------------------------------------------- */
// 	/* TEST 1 : Duplication normale                              */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 1] Duplication normale" C_RESET "\n");
// 	src = "Hello World";
// 	dup = ft_strdup(src);
// 	sys_dup = strdup(src);
// 	printf("-> Source   : \"%s\" (%p)\n", src, (void *)src);
// 	printf("-> ft_strdup: \"%s\" (%p)\n", dup ? dup : "NULL", (void *)dup);
// 	printf("-> strdup   : \"%s\" (%p)\n", sys_dup ? sys_dup : "NULL", (void *)sys_dup);
// 	if (dup && sys_dup && strcmp(dup, src) == 0 && dup != src)
// 		printf(C_GREEN "[ OK ]" C_RESET " Duplication correcte (contenu + nouvelle adresse)\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur de duplication\n");
// 	free(dup);
// 	free(sys_dup);

// 	/* --------------------------------------------------------- */
// 	/* TEST 2 : Chaine vide                                      */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 2] Chaine vide" C_RESET "\n");
// 	src = "";
// 	dup = ft_strdup(src);
// 	sys_dup = strdup(src);
// 	printf("-> Source   : \"%s\" (%p)\n", src, (void *)src);
// 	printf("-> ft_strdup: \"%s\" (%p)\n", dup ? dup : "NULL", (void *)dup);
// 	if (dup && sys_dup && strcmp(dup, src) == 0 && dup != src)
// 		printf(C_GREEN "[ OK ]" C_RESET " Duplication de chaine vide correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur sur chaine vide\n");
// 	free(dup);
// 	free(sys_dup);

// 	/* --------------------------------------------------------- */
// 	/* TEST 3 : Une seule lettre                                 */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 3] Une seule lettre" C_RESET "\n");
// 	src = "Z";
// 	dup = ft_strdup(src);
// 	sys_dup = strdup(src);
// 	printf("-> Source   : \"%s\"\n", src);
// 	printf("-> ft_strdup: \"%s\"\n", dup ? dup : "NULL");
// 	if (dup && sys_dup && strcmp(dup, src) == 0 && dup != src)
// 		printf(C_GREEN "[ OK ]" C_RESET " Duplication correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur de duplication\n");
// 	free(dup);
// 	free(sys_dup);

// 	/* --------------------------------------------------------- */
// 	/* TEST 4 : Chaine plus longue                               */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 4] Chaine plus longue" C_RESET "\n");
// 	src = "Ceci est une chaine un peu plus longue pour tester ft_strdup correctement.";
// 	dup = ft_strdup(src);
// 	sys_dup = strdup(src);
// 	printf("-> Longueur source : %zu\n", strlen(src));
// 	printf("-> Longueur dup    : %zu\n", dup ? strlen(dup) : 0);
// 	if (dup && sys_dup && strcmp(dup, src) == 0 && dup != src)
// 		printf(C_GREEN "[ OK ]" C_RESET " Duplication correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur de duplication\n");
// 	free(dup);
// 	free(sys_dup);

// 	/* --------------------------------------------------------- */
// 	/* TEST 5 : Caracteres speciaux / Extended ASCII             */
// 	/* --------------------------------------------------------- */
// 	printf("\n" C_CYAN "[TEST 5] Caracteres speciaux" C_RESET "\n");
// 	src = "test\200\201\202xyz";
// 	dup = ft_strdup(src);
// 	sys_dup = strdup(src);
// 	printf("-> Comparaison memcmp : %d\n", (dup && sys_dup) ? memcmp(dup, src, 10) : -1);
// 	if (dup && sys_dup && memcmp(dup, src, 10) == 0 && dup != src)
// 		printf(C_GREEN "[ OK ]" C_RESET " Duplication des caracteres speciaux correcte\n");
// 	else
// 		printf(C_RED "[ KO ]" C_RESET " Erreur sur caracteres speciaux\n");
// 	free(dup);
// 	free(sys_dup);
// }

int main(void) {
	test_ft_read();
	test_ft_strlen();
	test_ft_strcmp();
	test_ft_write();
	// test_ft_strcpy();
	return (0);
}
