/*********************************************
 * Id: griz3899
 *
 * Compile: gcc -Wall
 * Run: ./a.out input.txt
 *
 * Reads a file line by line and prints each
 * word on a separate line.
 *********************************************/

#define MAXTOKEN 256

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


void PrintToken(char *line, int start, int end);
void Tokenize(char *line, int length);
void PrintComment(char *line, int start, int end);


const char *operators[] =
{
   ":=", "..", "<<", ">>", "<>", "<=", ">=", "**", "!=", "=>", "{:", "}:", "<", ">", "(", ")", "+", "-", "*", "/", "|", "&", ";", ",", ":", "=", "$", "@", "[", "]", "{", "}"
};
const char *keywords[] =
{
   "accessor","and","array","bool","case","character","constant","else","elsif","end","exit","float","func","if","ifc","in","integer","is","mutator","natural","null","of","or","others","out","pkg","positive","proc","ptr","range","subtype","then","type","when","while"
};

const int num_keywords = sizeof(keywords) / sizeof(keywords[0]);
const int num_operators = sizeof(operators) / sizeof(operators[0]);

// This is a comment above a function :D
int main(int argc, char *argv[])
{
   if(argc<2)
   {
      printf("Please specify input file.\n");
      printf("%s /y/shared/Engineering/cs-drbc/assignments/cs210/x01_in1.txt\n", argv[0]);
      return 1;
   }
   FILE * fp;
   char * line = NULL;
   size_t len = 0;
   ssize_t read;

   fp = fopen(argv[1], "r");
   if (fp == NULL){
      printf("Error: Could not open file %s\n", argv[1]);
      exit(EXIT_FAILURE);
   }

   while ((read = getline(&line, &len, fp)) != -1) {
      Tokenize(line, read);
   }

   fclose(fp);
   if (line) {
      free(line);
   }
   exit(EXIT_SUCCESS);
}


// helper
void PrintComment(char *line, int start, int end)
{
   char token[MAXTOKEN];
   int len = end - start;
   if (len >= MAXTOKEN) len = MAXTOKEN - 1;
   strncpy(token, &line[start], len);
   token[len] = '\0';
   printf("Comment: %s\n", token);
}


// Print_Fun
void PrintToken(char *line, int start, int end)
{
   char token[MAXTOKEN];
   int i = start;

   while (i < end && isspace(line[i])) i++;
   int k = end - 1;
   while (k >= i && isspace(line[k])) k--;

   int len = k - i + 1;
   if (len <= 0) return;

   // copy substring to token
   if (len >= MAXTOKEN) len = MAXTOKEN - 1;
   strncpy(token, &line[i], len);
   token[len] = '\0';

   // checks for different types
   if (token[0] == '"')
   {
      printf("String: %s\n", token);
      return;
   }
   else if (token[0] == '\'')
   {
      printf("Char: %s\n", token);
      return;
   }

   else if (1)
   {
      for (int j = 0; j < num_keywords; j++)
      {
         if (strcmp(token, keywords[j]) == 0)
         {
            printf("Keyword: %s\n", token);
            return;
         }
      }
   }

   int dot_count = 0;
   if (isxdigit(token[0]))
   {
      int is_numeric = 1;
      for (int x = 0; x < len; x++)
      {
         if (token[x] == '.')
         {
            dot_count++;
            if (dot_count > 1)
            {
               is_numeric = 0;
               break;
            }
         }
         else if (!isxdigit(token[x]))
         {
            is_numeric = 0;
            break;
         }
      }

      if (is_numeric)
      {
         printf("Numeric: %s\n", token);
         return;
      }
   }

   if (isalpha(token[0]))
   {
      int is_identifier = 1;
      for (int x = 1; x < strlen(token); x++)
      {
         if (!isalnum(token[x]) && token[x] != '_')
         {
            is_identifier = 0;
            break;
         }
      }

      if (is_identifier)
      {
         printf("Identifier: %s\n", token);
         return;
      }
   }

   printf("Token: %s\n", token);
}


//FUNT
int startsWithOp(const char *line, int pos, int length)
{
   for (int i = 0; i < num_operators; i++)
   {
      int len = strlen(operators[i]);
      if (pos + len <= length && strncmp(&line[pos], operators[i], len) == 0)
      {
         return len;
      }
   }
   return 0;
}


// Break the line into tokens based on spaces
void Tokenize(char *line, int length)
{
   int comment_start = 0;
   int token_start = 0;
   static int in_comment = 0;
   for (int i = 0; i < length; i++)
   {


      if (!in_comment && line[i] == '/' && i + 1 < length && line[i+1] == '*')
      {
         in_comment = 1;
         comment_start = i;
         i++;

         int j = i + 1;
         while (j < length && isspace((unsigned char)line[j])) j++;
      }


      // Multi Line
      if (in_comment)
      {
         int close = -1;
         for (int j = i; j < length -1; j++)
         {
            if (line[j] == '*' && line[j+1] == '/')
            {
               close = j + 2; // endPos
               break;
            }
         }
         // No end
         if (close == -1)
         {
            int end = length;
            while (end > i && (line[end-1] == '\n' || line[end-1] == '\r'))
            {
               end--;
            }

            PrintComment(line, comment_start, end);
            return;
         }
         // End
         else
         {
            PrintComment(line, comment_start, close);
            in_comment = 0;
            token_start = close;
            comment_start = -1;
            i = close - 1;
            continue;
         }
      }


      //String
      if (line[i] == '"' && !in_comment)
      {
         if (i > token_start)
         {
            PrintToken(line, token_start, i); // check
         }

         int string_start = i;
         i++;
         while (i < length && line[i] != '"')
         {
            i++;
         }

         if (i < length && line[i] == '"')
         {
            i++;
         }

         PrintToken(line, string_start, i);
         token_start = i;
         i--;
         continue; //TODO
      }


      // Char
      if (line[i] == '\'' && !in_comment)
      {
         if (i + 3 < length && line[i+1] == '\\' && line[i+3] == '\'')
         {
            PrintToken(line, i, i + 4);
            i += 3;
            token_start = i + 1;
            continue;
         }


         if ( i + 2 < length && line[i+2] == '\'')
         {
            PrintToken(line, i, i + 3);
            i += 2;
            token_start = i + 1;
            continue;
         }
      }


      int opLen = startsWithOp(line, i, length);
      if (opLen > 0)
      {
       	 if (i > token_start)
         {
            PrintToken(line, token_start, i);
         }

         printf("Operator: %.*s\n", opLen, &line[i]);
         i += opLen - 1;
         token_start = i + 1;
         continue;
      }


      // Whitespace
      if (!in_comment && isspace((unsigned char) line[i]))
      {
         if (i > token_start)
         {
            PrintToken(line, token_start, i);
         }
         token_start = i + 1;
      }
   }
}
