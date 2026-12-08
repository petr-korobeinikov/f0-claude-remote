#include <string.h>

#include "layout_choice.h"
#include "layout_folder_fake.h"
#include "layout_notice.h"
#include "test.h"

#define LAYOUT_CHOICE_TEST_COUNT(files) (sizeof(files) / sizeof((files)[0]))

static const Layout layout_choice_test_fallback = {0};
static const Layout layout_choice_test_first = {0};
static const Layout layout_choice_test_second = {0};
static const Layout layout_choice_test_third = {0};

static void assert_chooses_second(const char* first, const char* second) {
    const LayoutFolderFakeFile files[] = {
        {first, &layout_choice_test_first, {0}},
        {second, &layout_choice_test_second, {0}},
    };
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    LayoutNotice notice;
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_second);
    layout_folder_fake_free(layout_folder);
}

static void test_the_first_by_name(void) {
    const LayoutFolderFakeFile files[] = {
        {"20-b", &layout_choice_test_second, {0}},
        {"10-a", &layout_choice_test_first, {0}},
        {"30-c", &layout_choice_test_third, {0}},
    };
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    LayoutNotice notice;
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_first);
    assert(layout_folder_fake_read_count(layout_folder) == 1);
    assert(strcmp(layout_folder_fake_read_name(layout_folder, 0), "10-a") == 0);
    layout_folder_fake_free(layout_folder);
}

static void test_the_order_of_names(void) {
    assert_chooses_second("b", "B");
    assert_chooses_second("B", "9-b");
    assert_chooses_second("9-b", "10-a");
}

static void test_a_rejected_file(void) {
    const LayoutFolderFakeFile files[] = {
        {"30-c", &layout_choice_test_third, {0}},
        {"10-a", NULL, {LayoutRejectionReasonType, 1}},
        {"20-b", &layout_choice_test_second, {0}},
    };
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    LayoutNotice notice;
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_second);
    assert(layout_folder_fake_read_count(layout_folder) == 2);
    assert(strcmp(layout_folder_fake_read_name(layout_folder, 0), "10-a") == 0);
    assert(strcmp(layout_folder_fake_read_name(layout_folder, 1), "20-b") == 0);
    layout_folder_fake_free(layout_folder);
}

static void test_no_file(void) {
    LayoutFolder* empty = layout_folder_fake_alloc(NULL, 0);
    LayoutNotice notice;
    assert(
        layout_choice_first(empty, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_fallback);
    assert(layout_folder_fake_read_count(empty) == 0);
    layout_folder_fake_free(empty);

    const LayoutFolderFakeFile files[] = {
        {"30-c", NULL, {LayoutRejectionReasonType, 1}},
        {"10-a", NULL, {LayoutRejectionReasonVersion, 2}},
        {"20-b", NULL, {LayoutRejectionReasonName, 3}},
    };
    LayoutFolder* rejected = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    assert(
        layout_choice_first(rejected, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_fallback);
    assert(layout_folder_fake_read_count(rejected) == 3);
    assert(strcmp(layout_folder_fake_read_name(rejected, 0), "10-a") == 0);
    assert(strcmp(layout_folder_fake_read_name(rejected, 1), "20-b") == 0);
    assert(strcmp(layout_folder_fake_read_name(rejected, 2), "30-c") == 0);
    layout_folder_fake_free(rejected);
}

static void test_a_name_too_long(void) {
    char too_long[LAYOUT_FOLDER_NAME_SIZE + 1];
    memset(too_long, 'a', LAYOUT_FOLDER_NAME_SIZE);
    too_long[LAYOUT_FOLDER_NAME_SIZE] = '\0';
    char longest[LAYOUT_FOLDER_NAME_SIZE];
    memset(longest, 'b', LAYOUT_FOLDER_NAME_SIZE - 1);
    longest[LAYOUT_FOLDER_NAME_SIZE - 1] = '\0';
    const LayoutFolderFakeFile files[] = {
        {too_long, &layout_choice_test_first, {0}},
        {longest, &layout_choice_test_second, {0}},
    };
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    LayoutNotice notice;
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_second);
    assert(layout_folder_fake_read_count(layout_folder) == 1);
    assert(strcmp(layout_folder_fake_read_name(layout_folder, 0), longest) == 0);
    layout_folder_fake_free(layout_folder);
}

static void test_a_rejected_file_named(void) {
    const LayoutFolderFakeFile files[] = {
        {"30-c", &layout_choice_test_third, {0}},
        {"20-b", NULL, {LayoutRejectionReasonField, 6}},
        {"10-a", NULL, {LayoutRejectionReasonVersion, 2}},
    };
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    LayoutNotice notice;
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_third);
    assert(strcmp(notice.file, "10-a") == 0);
    assert(notice.rejection.reason == LayoutRejectionReasonVersion);
    assert(notice.rejection.line == 2);
    assert(!notice.loaded);
    layout_folder_fake_free(layout_folder);

    char longest[LAYOUT_FOLDER_NAME_SIZE];
    memset(longest, 'a', LAYOUT_FOLDER_NAME_SIZE - 1);
    longest[LAYOUT_FOLDER_NAME_SIZE - 1] = '\0';
    const LayoutFolderFakeFile longest_files[] = {
        {longest, NULL, {LayoutRejectionReasonSize, 0}},
    };
    LayoutFolder* longest_folder =
        layout_folder_fake_alloc(longest_files, LAYOUT_CHOICE_TEST_COUNT(longest_files));
    assert(
        layout_choice_first(longest_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_fallback);
    assert(strcmp(notice.file, longest) == 0);
    assert(notice.rejection.reason == LayoutRejectionReasonSize);
    assert(notice.rejection.line == 0);
    assert(!notice.loaded);
    layout_folder_fake_free(longest_folder);
}

static void test_a_block_named(void) {
    const LayoutFolderFakeFile files[] = {
        {"20-b", NULL, {LayoutRejectionReasonField, 6}},
        {"10-a", &layout_choice_test_first, {LayoutRejectionReasonKey, 12}},
    };
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    LayoutNotice notice;
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_first);
    assert(strcmp(notice.file, "10-a") == 0);
    assert(notice.rejection.reason == LayoutRejectionReasonKey);
    assert(notice.rejection.line == 12);
    assert(notice.loaded);
    assert(layout_folder_fake_read_count(layout_folder) == 1);
    layout_folder_fake_free(layout_folder);

    const LayoutFolderFakeFile after_files[] = {
        {"20-b", NULL, {LayoutRejectionReasonField, 6}},
        {"10-a", &layout_choice_test_first, {LayoutRejectionReasonKey, 12}},
        {"05-x", NULL, {LayoutRejectionReasonField, 6}},
    };
    LayoutFolder* after_folder =
        layout_folder_fake_alloc(after_files, LAYOUT_CHOICE_TEST_COUNT(after_files));
    assert(
        layout_choice_first(after_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_first);
    assert(strcmp(notice.file, "05-x") == 0);
    assert(notice.rejection.reason == LayoutRejectionReasonField);
    assert(notice.rejection.line == 6);
    assert(!notice.loaded);
    layout_folder_fake_free(after_folder);
}

static void test_none_named(void) {
    LayoutNotice notice = {.file = "05-old"};
    LayoutFolder* empty = layout_folder_fake_alloc(NULL, 0);
    assert(
        layout_choice_first(empty, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_fallback);
    assert(notice.file[0] == '\0');
    layout_folder_fake_free(empty);

    const LayoutFolderFakeFile files[] = {
        {"20-b", NULL, {0}},
        {"10-a", &layout_choice_test_first, {0}},
    };
    strcpy(notice.file, "05-old");
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_first);
    assert(notice.file[0] == '\0');
    layout_folder_fake_free(layout_folder);
}

static void test_a_hidden_file(void) {
    const LayoutFolderFakeFile files[] = {
        {".DS_Store", NULL, {0}},
        {"._10-a", NULL, {0}},
        {"10-a", &layout_choice_test_first, {0}},
    };
    LayoutFolder* layout_folder = layout_folder_fake_alloc(files, LAYOUT_CHOICE_TEST_COUNT(files));
    LayoutNotice notice;
    assert(
        layout_choice_first(layout_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_first);
    assert(layout_folder_fake_read_count(layout_folder) == 1);
    assert(strcmp(layout_folder_fake_read_name(layout_folder, 0), "10-a") == 0);
    assert(notice.file[0] == '\0');
    layout_folder_fake_free(layout_folder);

    const LayoutFolderFakeFile hidden_files[] = {
        {".DS_Store", NULL, {0}},
    };
    LayoutFolder* hidden_folder =
        layout_folder_fake_alloc(hidden_files, LAYOUT_CHOICE_TEST_COUNT(hidden_files));
    assert(
        layout_choice_first(hidden_folder, &layout_choice_test_fallback, &notice) ==
        &layout_choice_test_fallback);
    assert(layout_folder_fake_read_count(hidden_folder) == 0);
    assert(notice.file[0] == '\0');
    layout_folder_fake_free(hidden_folder);
}

int main(void) {
    test_run(test_the_first_by_name);
    test_run(test_the_order_of_names);
    test_run(test_a_rejected_file);
    test_run(test_no_file);
    test_run(test_a_name_too_long);
    test_run(test_a_rejected_file_named);
    test_run(test_a_block_named);
    test_run(test_none_named);
    test_run(test_a_hidden_file);
    return 0;
}
