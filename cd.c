#include <stdio.h>
#include <libxml/parser.h>
#include <libxml/tree.h>

void parseXML(const char *filename) {
    xmlDoc *doc = xmlReadFile(filename, NULL, 0);
    if (doc == NULL) {
        fprintf(stderr, "Could not parse XML file: %s\n", filename);
        return;
    }

    xmlNode *root = xmlDocGetRootElement(doc);
    printf("Root element: %s\n", root->name);

    // Traverse children
    for (xmlNode *node = root->children; node; node = node->next) {
        if (node->type == XML_ELEMENT_NODE) {
            printf("Element: %s\n", node->name);
            xmlChar *content = xmlNodeGetContent(node);
            printf("  Content: %s\n", content);
            xmlFree(content);
        }
    }

    xmlFreeDoc(doc);
    xmlCleanupParser();
}

int main() {
    const char *filename = "sample.xml";
    parseXML(filename);
    return 0;
}
