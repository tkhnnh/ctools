#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>

static void print_mode(mode_t mode) 
{
	const mode_t masks[9] = { S_IRUSR, S_IWUSR, S_IXUSR,
				  S_IRGRP, S_IWGRP, S_IXGRP,
				  S_IROTH, S_IWOTH, S_IXOTH };
	const char letters[] = "rwxrwxrwx";

	putchar(S_ISDIR(mode) ? 'd' : '-');
	for (int i = 0; i < 9; i++) 
	{
		putchar((mode & masks[i]) ? letters[i] : '-');
	}
	putchar(' ');
}


static int recon(const char *path)
{
	struct stat buf;
	if (stat(path, &buf)  == -1) 
	{
		fprintf(stderr, "myls: %s: %s\n", path, strerror(errno));
		return -1;
	}
	print_mode(buf.st_mode);
	return 0;

}

static int print_total(char *path, size_t size, const char *dir, struct dirent *de) 
{
	long long blocks = 0;
	struct stat buf
	while (( de = readdir(dr)) != NULL)
	{
		if (de->d_name[0] != '.') 
		{
			if (get_path(path, size, dir, de) == -1) continue;
			


}


static int get_path(char *path, size_t size,const char *dir, struct dirent *de)
{
	
	int len = snprintf(path, size, "%s/%s", dir, de->d_name);
	if (len < 0 |  (size_t) len  >= size)
	{
		fprintf(stderr, "myls: path too long: %s/%s\n", dir, de->d_name);
		return -1;
	}
	return 0;
}

static int list(const char *dir) 
{
	DIR *dr = opendir(dir);
	struct dirent *de;
	int rc_status = 0;
	char path[4096];

	if (dr == NULL) 
	{
		return -1;
	}

	while ((de = readdir(dr)) != NULL)
	{
		if (get_path(path,sizeof path,dir, de) == -1) continue;

		print_total(path);
	}
	rewinddir(dr);
	puts(" ");
	while ((de = readdir(dr)) != NULL) 
	{
		if (de->d_name[0] != '.') 
		{
			if (get_path(path, sizeof path,dir,de) == -1) continue;
			if (recon(path) == -1) 
			{	
				rc_status = -1;
				continue;
			}
			printf("%s\n", de->d_name);
		}
	}
	closedir(dr);
	return rc_status;
}



int main(int argc, char* argv[]) 
{
	int status = 0;
	if (argc == 1)
	{
		if(list(".") == -1)
		{
			fprintf(stderr,"myls: %s\n", strerror(errno));
			status = 1;
		}
		return status;
	}

	for(int i = 1; i < argc; i++) {
		if (list(argv[i]) == -1) 
		{
			fprintf(stderr, "myls: cannot access '%s': %s\n", argv[i],strerror(errno));
			status = 1;
		}
	}

	return status;
}

