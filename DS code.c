#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tab {
    char title[100];
    struct Tab* prev;
    struct Tab* next;
} Tab;

typedef struct BrowserTabs {
    Tab* current_tab;
} BrowserTabs;

// Function to create a new tab
Tab* create_tab(const char* title) {
    Tab* new_tab = (Tab*)malloc(sizeof(Tab));
    strcpy(new_tab->title, title);
    new_tab->prev = NULL;
    new_tab->next = NULL;
    return new_tab;
}

// Function to open a new tab
void open_tab(BrowserTabs* browser, const char* title) {
    Tab* new_tab = create_tab(title);
    if (browser->current_tab == NULL) {
        browser->current_tab = new_tab;
    } else {
        new_tab->prev = browser->current_tab;
        browser->current_tab->next = new_tab;
        browser->current_tab = new_tab;
    }
    printf("Opened tab: %s\n", title);
}

// Function to close the current tab
void close_tab(BrowserTabs* browser) {
    if (browser->current_tab == NULL) {
        printf("No tab to close.\n");
        return;
    }
    
    printf("Closed tab: %s\n", browser->current_tab->title);
    Tab* tab_to_close = browser->current_tab;

    if (tab_to_close->prev) {
        browser->current_tab = tab_to_close->prev;
        browser->current_tab->next = NULL;
    } else {
        browser->current_tab = NULL;
    }
    
    free(tab_to_close);
}

// Function to switch to the previous tab
void switch_to_previous_tab(BrowserTabs* browser) {
    if (browser->current_tab && browser->current_tab->prev) {
        browser->current_tab = browser->current_tab->prev;
        printf("Switched to previous tab: %s\n", browser->current_tab->title);
    } else {
        printf("No previous tab.\n");
    }
}

// Function to switch to the next tab
void switch_to_next_tab(BrowserTabs* browser) {
    if (browser->current_tab && browser->current_tab->next) {
        browser->current_tab = browser->current_tab->next;
        printf("Switched to next tab: %s\n", browser->current_tab->title);
    } else {
        printf("No next tab.\n");
    }
}

// Function to get the current tab title
const char* current_tab_title(BrowserTabs* browser) {
    if (browser->current_tab) {
        return browser->current_tab->title;
    }
    return "No current tab.";
}

// Main function to demonstrate the browser tab system
int main() {
    BrowserTabs browser;
    browser.current_tab = NULL;

    open_tab(&browser, "Google");
    open_tab(&browser, "Stack Overflow");
    open_tab(&browser, "GitHub");

    printf("Current tab: %s\n", current_tab_title(&browser));
    switch_to_previous_tab(&browser);
    printf("Current tab: %s\n", current_tab_title(&browser));
    close_tab(&browser);
    printf("Current tab: %s\n", current_tab_title(&browser));
    switch_to_next_tab(&browser);
    printf("Current tab: %s\n", current_tab_title(&browser));

    // Clean up remaining tabs
    while (browser.current_tab != NULL) {
        close_tab(&browser);
    }

    return 0;
}
