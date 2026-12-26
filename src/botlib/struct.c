/* l_struct.c; the DC build writes structures with fn_8c054e86, the filesystem's printf. */
#define strcmp _builtin_strcmp
#define NULL ((void *)0)
#define MAX_TOKEN 64
#define TT_STRING 1
#define TT_LITERAL 2
#define TT_NUMBER 3
#define TT_PUNCTUATION 5
#define TT_FLOAT 0x0800
#define MAX_STRINGFIELD 80
#define FT_CHAR 1
#define FT_INT 2
#define FT_FLOAT 3
#define FT_STRING 4
#define FT_STRUCT 6
#define FT_TYPE 0x00FF
#define FT_ARRAY 0x0100
#define FT_BOUNDED 0x0200
#define FT_UNSIGNED 0x0400
#define Maximum(x, y) (x > y ? x : y)
#define Minimum(x, y) (x < y ? x : y)

typedef enum {qfalse, qtrue} qboolean;
typedef int FILE;

typedef struct token_s {
    char string[MAX_TOKEN];
    int type;
    int subtype;
    unsigned long intvalue;
    float floatvalue;
    char *whitespace_p;
    char *endwhitespace_p;
    int line;
    int linescrossed;
    struct token_s *next;
} token_t;

typedef struct source_s source_t;

typedef struct fielddef_s {
    char *name;
    int offset;
    int type;
    int maxarray;
    float floatmin, floatmax;
    struct structdef_s *substruct;
} fielddef_t;

typedef struct structdef_s {
    int size;
    fielddef_t *fields;
} structdef_t;

int strcmp(const char *, const char *);
char *strncpy(char *, const char *, unsigned long);
int sprintf(char *, const char *, ...);
unsigned long strlen(const char *);
int fn_8c054e86(FILE *fp, char *fmt, ...);
void StripDoubleQuotes(char *string);
void StripSingleQuotes(char *string);
void SourceError(source_t *source, char *str, ...);
int PC_ExpectTokenString(source_t *source, char *string);
int PC_ExpectTokenType(source_t *source, int type, int subtype, token_t *token);
int PC_ExpectAnyToken(source_t *source, token_t *token);
int PC_CheckTokenString(source_t *source, char *string);
void PC_UnreadLastToken(source_t *source);
int ReadStructure(source_t *source, structdef_t *def, char *structure);
int WriteStructWithIndent(FILE *fp, structdef_t *def, char *structure, int indent);

fielddef_t *FindField(fielddef_t *defs, char *name)
{
	int i;

	for (i = 0; defs[i].name; i++)
	{
		if (!strcmp(defs[i].name, name)) return &defs[i];
	}
	return NULL;
}
qboolean ReadNumber(source_t *source, fielddef_t *fd, void *p)
{
	token_t token;
	int negative = qfalse;
	long int intval, intmin = 0, intmax = 0;
	double floatval;

	if (!PC_ExpectAnyToken(source, &token)) return 0;
	if (token.type == TT_PUNCTUATION)
	{
		if (fd->type & FT_UNSIGNED)
		{
			SourceError(source, "expected unsigned value, found %s", token.string);
			return 0;
		}
		if (strcmp(token.string, "-"))
		{
			SourceError(source, "unexpected punctuation %s", token.string);
			return 0;
		}
		negative = qtrue;
		if (!PC_ExpectAnyToken(source, &token)) return 0;
	}
	if (token.type != TT_NUMBER)
	{
		SourceError(source, "expected number, found %s", token.string);
		return 0;
	}
	if (token.subtype & TT_FLOAT)
	{
		if ((fd->type & FT_TYPE) != FT_FLOAT)
		{
			SourceError(source, "unexpected float");
			return 0;
		}
		floatval = token.floatvalue;
		if (negative) floatval = -floatval;
		if (fd->type & FT_BOUNDED)
		{
			if (floatval < fd->floatmin || floatval > fd->floatmax)
			{
				SourceError(source, "float out of range [%f, %f]", fd->floatmin, fd->floatmax);
				return 0;
			}
		}
		*(float *) p = (float) floatval;
		return 1;
	}
	intval = token.intvalue;
	if (negative) intval = -intval;
	if ((fd->type & FT_TYPE) == FT_CHAR)
	{
		if (fd->type & FT_UNSIGNED) {intmin = 0; intmax = 255;}
		else {intmin = -128; intmax = 127;}
	}
	if ((fd->type & FT_TYPE) == FT_INT)
	{
		if (fd->type & FT_UNSIGNED) {intmin = 0; intmax = 65535;}
		else {intmin = -32768; intmax = 32767;}
	}
	if ((fd->type & FT_TYPE) == FT_CHAR || (fd->type & FT_TYPE) == FT_INT)
	{
		if (fd->type & FT_BOUNDED)
		{
			intmin = Maximum(intmin, fd->floatmin);
			intmax = Minimum(intmax, fd->floatmax);
		}
		if (intval < intmin || intval > intmax)
		{
			SourceError(source, "value %d out of range [%d, %d]", intval, intmin, intmax);
			return 0;
		}
	}
	else if ((fd->type & FT_TYPE) == FT_FLOAT)
	{
		if (fd->type & FT_BOUNDED)
		{
			if (intval < fd->floatmin || intval > fd->floatmax)
			{
				SourceError(source, "value %d out of range [%f, %f]", intval, fd->floatmin, fd->floatmax);
				return 0;
			}
		}
	}
	if ((fd->type & FT_TYPE) == FT_CHAR)
	{
		if (fd->type & FT_UNSIGNED) *(unsigned char *) p = (unsigned char) intval;
		else *(char *) p = (char) intval;
	}
	else if ((fd->type & FT_TYPE) == FT_INT)
	{
		if (fd->type & FT_UNSIGNED) *(unsigned int *) p = (unsigned int) intval;
		else *(int *) p = (int) intval;
	}
	else if ((fd->type & FT_TYPE) == FT_FLOAT)
	{
		*(float *) p = (float) intval;
	}
	return 1;
}
qboolean ReadChar(source_t *source, fielddef_t *fd, void *p)
{
	token_t token;

	if (!PC_ExpectAnyToken(source, &token)) return 0;
	if (token.type == TT_LITERAL)
	{
		StripSingleQuotes(token.string);
		*(char *) p = token.string[0];
	}
	else
	{
		PC_UnreadLastToken(source);
		if (!ReadNumber(source, fd, p)) return 0;
	}
	return 1;
}
int ReadString(source_t *source, fielddef_t *fd, void *p)
{
	token_t token;

	(void)fd;
	if (!PC_ExpectTokenType(source, TT_STRING, 0, &token)) return 0;
	StripDoubleQuotes(token.string);
	strncpy((char *) p, token.string, MAX_STRINGFIELD);
	((char *)p)[MAX_STRINGFIELD-1] = '\0';
	return 1;
}
int ReadStructure(source_t *source, structdef_t *def, char *structure)
{
	token_t token;
	fielddef_t *fd;
	void *p;
	int num;

	if (!PC_ExpectTokenString(source, "{")) return 0;
	while(1)
	{
		if (!PC_ExpectAnyToken(source, &token)) return qfalse;
		if (!strcmp(token.string, "}")) break;
		fd = FindField(def->fields, token.string);
		if (!fd)
		{
			SourceError(source, "unknown structure field %s", token.string);
			return qfalse;
		}
		if (fd->type & FT_ARRAY)
		{
			num = fd->maxarray;
			if (!PC_ExpectTokenString(source, "{")) return qfalse;
		}
		else
		{
			num = 1;
		}
		p = (void *)(structure + fd->offset);
		while (num-- > 0)
		{
			if (fd->type & FT_ARRAY)
			{
				if (PC_CheckTokenString(source, "}")) break;
			}
			switch(fd->type & FT_TYPE)
			{
				case FT_CHAR:
				{
					if (!ReadChar(source, fd, p)) return qfalse;
					p = (char *) p + sizeof(char);
					break;
				}
				case FT_INT:
				{
					if (!ReadNumber(source, fd, p)) return qfalse;
					p = (char *) p + sizeof(int);
					break;
				}
				case FT_FLOAT:
				{
					if (!ReadNumber(source, fd, p)) return qfalse;
					p = (char *) p + sizeof(float);
					break;
				}
				case FT_STRING:
				{
					if (!ReadString(source, fd, p)) return qfalse;
					p = (char *) p + MAX_STRINGFIELD;
					break;
				}
				case FT_STRUCT:
				{
					if (!fd->substruct)
					{
						SourceError(source, "BUG: no sub structure defined");
						return qfalse;
					}
					ReadStructure(source, fd->substruct, (char *) p);
					p = (char *) p + fd->substruct->size;
					break;
				}
			}
			if (fd->type & FT_ARRAY)
			{
				if (!PC_ExpectAnyToken(source, &token)) return qfalse;
				if (!strcmp(token.string, "}")) break;
				if (strcmp(token.string, ","))
				{
					SourceError(source, "expected a comma, found %s", token.string);
					return qfalse;
				}
			}
		}
	}
	return qtrue;
}
int WriteIndent(FILE *fp, int indent)
{
	while(indent-- > 0)
	{
		if (fn_8c054e86(fp, "\t") < 0) return qfalse;
	}
	return qtrue;
}
int WriteFloat(FILE *fp, float value)
{
	char buf[128];
	int l;

	sprintf(buf, "%f", value);
	l = strlen(buf);
	while(l-- > 1)
	{
		if (buf[l] != '0' && buf[l] != '.') break;
		if (buf[l] == '.')
		{
			buf[l] = 0;
			break;
		}
		buf[l] = 0;
	}
	if (fn_8c054e86(fp, "%s", buf) < 0) return 0;
	return 1;
}
int WriteStructWithIndent(FILE *fp, structdef_t *def, char *structure, int indent)
{
	int i, num;
	void *p;
	fielddef_t *fd;

	if (!WriteIndent(fp, indent)) return qfalse;
	if (fn_8c054e86(fp, "{\r\n") < 0) return qfalse;

	indent++;
	for (i = 0; def->fields[i].name; i++)
	{
		fd = &def->fields[i];
		if (!WriteIndent(fp, indent)) return qfalse;
		if (fn_8c054e86(fp, "%s\t", fd->name) < 0) return qfalse;
		p = (void *)(structure + fd->offset);
		if (fd->type & FT_ARRAY)
		{
			num = fd->maxarray;
			if (fn_8c054e86(fp, "{") < 0) return qfalse;
		}
		else
		{
			num = 1;
		}
		while(num-- > 0)
		{
			switch(fd->type & FT_TYPE)
			{
				case FT_CHAR:
				{
					if (fn_8c054e86(fp, "%d", *(char *) p) < 0) return qfalse;
					p = (char *) p + sizeof(char);
					break;
				}
				case FT_INT:
				{
					if (fn_8c054e86(fp, "%d", *(int *) p) < 0) return qfalse;
					p = (char *) p + sizeof(int);
					break;
				}
				case FT_FLOAT:
				{
					if (!WriteFloat(fp, *(float *)p)) return qfalse;
					p = (char *) p + sizeof(float);
					break;
				}
				case FT_STRING:
				{
					if (fn_8c054e86(fp, "\"%s\"", (char *) p) < 0) return qfalse;
					p = (char *) p + MAX_STRINGFIELD;
					break;
				}
				case FT_STRUCT:
				{
					if (!WriteStructWithIndent(fp, fd->substruct, structure, indent)) return qfalse;
					p = (char *) p + fd->substruct->size;
					break;
				}
			}
			if (fd->type & FT_ARRAY)
			{
				if (num > 0)
				{
					if (fn_8c054e86(fp, ",") < 0) return qfalse;
				}
				else
				{
					if (fn_8c054e86(fp, "}") < 0) return qfalse;
				}
			}
		}
		if (fn_8c054e86(fp, "\r\n") < 0) return qfalse;
	}
	indent--;

	if (!WriteIndent(fp, indent)) return qfalse;
	if (fn_8c054e86(fp, "}\r\n") < 0) return qfalse;
	return qtrue;
}
int WriteStructure(FILE *fp, structdef_t *def, char *structure)
{
	return WriteStructWithIndent(fp, def, structure, 0);
}


