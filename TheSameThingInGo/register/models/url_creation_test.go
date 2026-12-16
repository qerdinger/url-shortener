package models

import (
	"testing"
)

func TestSetUrlValid(t *testing.T) {
	var u UrlCreation
	if err := u.SetUrl("https://example.com/p?q=1"); err != nil {
		t.Fatal(err)
	}
	got, err := u.GetUrl()
	if err != nil || got != "https://example.com/p?q=1" {
		t.Fatalf("got %q, %v", got, err)
	}
	if u.GetUrlAsURL().Host != "example.com" {
		t.Fatal("bad host")
	}
}

func TestSetUrlInvalid(t *testing.T) {
	for _, s := range []string{"not a url", "/relative", ""} {
		var u UrlCreation
		if err := u.SetUrl(s); err != ErrInvalidURL {
			t.Fatalf("%q: expected ErrInvalidURL, got %v", s, err)
		}
	}
}

func TestGetUrlUnset(t *testing.T) {
	var u UrlCreation
	if _, err := u.GetUrl(); err == nil {
		t.Fatal("expected error")
	}
	if u.GetUrlAsURL() != nil {
		t.Fatal("expected nil")
	}
}

func TestUnmarshalJSON(t *testing.T) {
	var u UrlCreation
	if err := u.UnmarshalJSON([]byte(`{"url":"https://a.b"}`)); err != nil {
		t.Fatal(err)
	}
	if err := u.UnmarshalJSON([]byte(`{}`)); err != nil {
		t.Fatal(err)
	}
	if err := u.UnmarshalJSON([]byte(`{not json`)); err == nil {
		t.Fatal("expected error")
	}
	if err := u.UnmarshalJSON([]byte(`{"url":"nope"}`)); err == nil {
		t.Fatal("expected error")
	}
}

func TestString(t *testing.T) {
	var u UrlCreation
	if u.String() != "UrlCreation{url='<nil>'}" {
		t.Fatal(u.String())
	}
	_ = u.SetUrl("http://x.io")
	if u.String() != "UrlCreation{url='http://x.io'}" {
		t.Fatal(u.String())
	}
}
