#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>


static int recon(const char *path)
{
	struct stat buf;
	if (stat(path, &buf)  == -1) {
		fprintf(stderr, "myls: %s: %s\n", path, strerror(errno));
		return -1;
	}
	printf("%lld bytes %o ", (long long) buf.st_size, buf.st_mode);
	return 0;

}

static int list(const char *dir) 
{
	DIR *dr = opendir(dir);
	struct dirent *de;
	int rc_status = 0;
	
	if (dr == NULL) 
	{
		return -1;
	}

	while ((de = readdir(dr)) != NULL) 
	{
		if (de->d_name[0] != '.') 
		{
			char path[4096];
			int len = snprintf(path, sizeof path, "%s/%s", dir, de->d_name);
			if (len < 0 || (size_t)len >= sizeof path) 
			{
				fprintf(stderr, "myls: path too long: %s/%s\n", dir, de->d_name);
				continue;
			}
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

