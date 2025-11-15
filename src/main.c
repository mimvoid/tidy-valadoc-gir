#include <stdio.h>
#include <string.h>

#include <libxml/parser.h>
#include <libxml/xpath.h>

static const char *USAGE = "Usage: %s [OPTIONS] <INPUT> <OUTPUT>\n";
static const char *HELP = "Usage: %s [OPTIONS] <INPUT> <OUTPUT>\n"
                          "\n"
                          "Arguments:\n"
                          "  <INPUT>   The GIR file to read from\n"
                          "  <OUTPUT>  The GIR file to write to\n"
                          "\n"
                          "Options:\n"
                          "  -v, --version  Print version\n"
                          "  -h, --help     Print help\n";

struct Args {
  char *input;
  char *output;
};

xmlXPathObjectPtr getNodeSet(const xmlDocPtr doc, const xmlChar *xpath);

int parseArgs(struct Args *args, int argc, char **argv);
int editGir(const char *input, const char *output);
int cleanDocs(xmlDocPtr gir);
// void cleanDocContent(xmlNodePtr docNode);

int main(int argc, char **argv) {
  // Set up and parse arguments
  struct Args args = {.input = NULL, .output = NULL};
  int exitCode = parseArgs(&args, argc, argv);

  if (exitCode != -1) {
    return exitCode;
  }

  return editGir(args.input, args.output);
}

int editGir(const char *input, const char *output) {
  xmlDocPtr gir = xmlParseFile(input);
  if (gir == NULL) {
    fprintf(stderr, "Failed to parse document at %s\n", input);
    return 1;
  }

  int exitCode = cleanDocs(gir);
  if (exitCode == 0) {
    xmlSaveFile(output, gir);
  }

  xmlFreeDoc(gir);
  xmlCleanupParser();
  return exitCode;
}

xmlXPathObjectPtr getNodeSet(const xmlDocPtr doc, const xmlChar *xpath) {
  if (xpath == NULL) {
    printf("No XPath expression provided\n");
    return NULL;
  }

  xmlXPathContextPtr context = xmlXPathNewContext(doc);
  if (context == NULL) {
    printf("Error in xmlXPathNewContext\n");
    return NULL;
  }

  xmlXPathObjectPtr result = xmlXPathEvalExpression(xpath, context);
  xmlXPathFreeContext(context);

  if (result == NULL) {
    printf("Error in xmlXPathEvalExpression\n");
    return NULL;
  }

  return result;
}

// void cleanDocContent(xmlNodePtr docNode) {
//   xmlChar *text = xmlNodeGetContent(docNode);
// }

int cleanDocs(xmlDocPtr gir) {
  // Find all <doc> tags, independent of namespaces
  xmlXPathObjectPtr xpathResult = getNodeSet(gir, (const xmlChar *)"//*[local-name()='doc']");
  if (xpathResult == NULL) {
    return 1;
  }

  xmlNodeSetPtr nodeset = xpathResult->nodesetval;

  if (xmlXPathNodeSetIsEmpty(nodeset)) {
    printf("No <doc> tags found in input file, writing as-is.\n");
  } else {
    // Clean text content for all found <doc> tags
    for (int i = 0; i < nodeset->nodeNr; i++) {
      // TODO
      printf("Found a <doc> tag\n");
      // cleanDocContent(nodeset->nodeTab[i]);
    }
  }

  xmlXPathFreeObject(xpathResult);
  return 0;
}

int parseArgs(struct Args *args, int argc, char **argv) {
  for (int i = 1; i < argc; i++) {
    char *arg = argv[i];

    if (strcmp(arg, "--help") == 0 || strcmp(arg, "-h") == 0) {
      printf(HELP, argv[0]);
      return 0;
    }
    if (strcmp(arg, "--version") == 0 || strcmp(arg, "-v") == 0) {
      printf("TODO");
      return 0;
    }
    if (strncmp(arg, "-", 1) == 0) {
      fprintf(stderr, "Unknown option %s\n", arg);
      printf(HELP, argv[0]);
      return 1;
    }

    if (args->input == NULL) {
      args->input = arg;
    } else if (args->output == NULL) {
      args->output = arg;
    } else {
      fprintf(stderr, "Too many arguments given!\n");
      fprintf(stderr, USAGE, argv[0]);
      return 1;
    }
  }

  if (args->input == NULL || args->output == NULL) {
    fprintf(stderr, "Not enough arguments given!\n");
    fprintf(stderr, USAGE, argv[0]);
    return 1;
  }

  return -1;
}
