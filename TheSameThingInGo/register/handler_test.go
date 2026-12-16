package register

import (
	"strings"
	"testing"
)

func TestValidURL(t *testing.T) {
	r := HandleRequest(Request{Body: `{"url": "https://example.com/path?q=1"}`})
	if r.StatusCode != 201 {
		t.Fatal(r.StatusCode)
	}
	if r.Headers["Content-Type"] != "application/json" {
		t.Fatal("header")
	}
	if !strings.Contains(r.Body, "https://example.com/path?q=1") {
		t.Fatal(r.Body)
	}
}

func TestErrors(t *testing.T) {
	for _, body := range []string{`{"url": "not a url"}`, `{not json`, ``, `{}`} {
		r := HandleRequest(Request{Body: body})
		if r.StatusCode != 500 {
			t.Fatalf("%q: %d", body, r.StatusCode)
		}
		if !strings.Contains(r.Body, "Error whilst parsing body") {
			t.Fatal(r.Body)
		}
	}
}
