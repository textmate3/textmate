#include <buffer/buffer.h>
#include <selection/selection.h>

// The status bar and Go to Line count columns as they look: a tab runs to the
// next tab stop and a wide character is two. The selection string everything
// else reads counts bytes, which is the same only for ASCII without tabs.

// A tab, café, a space, a family of four joined by zero width joiners, then x.
// The x is byte 32 of the line and visual column 11, with tabs four wide.
static std::string const Line = "\tcaf\xC3\xA9 \xF0\x9F\x91\xA8\xE2\x80\x8D\xF0\x9F\x91\xA9\xE2\x80\x8D\xF0\x9F\x91\xA7\xE2\x80\x8D\xF0\x9F\x91\xA6x\n";

static std::string const Text = Line + "abc\n";

// That line, then abc, with tabs four wide.
struct fixture_t
{
	fixture_t () : buf(Text.c_str()) { buf.indent() = text::indent_t(4); }
	ng::buffer_t buf;
};

void test_visual_columns_expand_tabs_and_count_wide_characters_two ()
{
	fixture_t fixture;
	ng::buffer_t& buf = fixture.buf;
	OAK_ASSERT_EQ(ng::to_s(buf, ng::ranges_t(32)), "1:33");
	OAK_ASSERT_EQ(ng::to_visual_s(buf, ng::ranges_t(32)), "1:12");
	OAK_ASSERT_EQ(ng::to_visual_s(buf, ng::ranges_t(1)), "1:5");
	OAK_ASSERT_EQ(ng::to_visual_s(buf, ng::ranges_t(0)), "1");
}

void test_visual_ranges_keep_their_shape ()
{
	fixture_t fixture;
	ng::buffer_t& buf = fixture.buf;
	OAK_ASSERT_EQ(ng::to_visual_s(buf, ng::range_t(1, 32)), "1:5-1:12");
	OAK_ASSERT_EQ(ng::to_visual_s(buf, ng::range_t(1, 32, true)), "1:5x1:12");
}

void test_visual_columns_count_virtual_space ()
{
	fixture_t fixture;
	ng::buffer_t& buf = fixture.buf;
	ng::index_t const endOfSecondLine(buf.eol(1), 2);
	OAK_ASSERT_EQ(ng::to_visual_s(buf, ng::range_t(endOfSecondLine, endOfSecondLine, false, true)), "2:6");
}

void test_visual_columns_lead_back_to_the_same_place ()
{
	fixture_t fixture;
	ng::buffer_t& buf = fixture.buf;
	OAK_ASSERT_EQ(ng::to_s(buf, ng::convert_visual(buf, text::selection_t("1:12"))), "1:33");
	OAK_ASSERT_EQ(ng::to_s(buf, ng::convert_visual(buf, text::selection_t("1:5-1:12"))), "1:2-1:33");
	OAK_ASSERT_EQ(ng::to_s(buf, ng::convert_visual(buf, text::selection_t("2:3"))), "2:3");
}

void test_a_visual_column_inside_a_tab_is_the_tab ()
{
	fixture_t fixture;
	ng::buffer_t& buf = fixture.buf;
	OAK_ASSERT_EQ(ng::to_s(buf, ng::convert_visual(buf, text::selection_t("1:3"))), "1");
}

void test_a_visual_column_past_the_end_is_the_end ()
{
	fixture_t fixture;
	ng::buffer_t& buf = fixture.buf;
	OAK_ASSERT_EQ(ng::to_s(buf, ng::convert_visual(buf, text::selection_t("2:40"))), "2:4");
	OAK_ASSERT_EQ(ng::to_s(buf, ng::convert_visual(buf, text::selection_t("9:1"))), "3");
}
