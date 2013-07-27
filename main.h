#define MAXIMUM_ELEMENTS 100
#define MAXIMUM_ELEMENT_SIZE 50

unsigned int getPosition(const char *string)
{
   unsigned int i = 0;

   while (isspace(string[i]) && string[i] != '\0')
   {
      i++;
   }

   return i;
}

char *parseParameter(char *inputParameter)
{
	unsigned int j = 0;
	unsigned int k = strlen(inputParameter);
	char *chrParameter = malloc(MAXIMUM_ELEMENT_SIZE);

	if(k == 0)
	{
		return (char *)NULL;
	}

	for(; j < k; j ++)
	{
		if(inputParameter[j] != ' ')
		{
			chrParameter[j] = inputParameter[j];
			chrParameter[j + 1] = '\0';
		}
		else
		{
			return chrParameter;
		}
	}

	return chrParameter;
}

char **parseString(char *line)
{
	unsigned int j = 0;
	unsigned int offset = 0;
	char **chrArguments = (char **) malloc(sizeof(char *) * MAXIMUM_ELEMENTS);

	while ((chrArguments[j] = parseParameter(line + offset)) != NULL)
	{
		offset += strlen(chrArguments[j]);
		offset += getPosition(line + offset);
		j ++;
	}

	return chrArguments;
}

void freeArgument(char **arguments)
{
	unsigned int j = 0;

	for (; (arguments[j] != NULL); j ++)
	{
		//printf("%s\n", arguments[j]);
		free(arguments[j]);
	}

	free(arguments);
}
