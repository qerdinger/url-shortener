package gotosvc

import (
	"errors"
	"io"
	"net/http"
	"strings"
	"testing"
)

type rt func(*http.Request) (*http.Response, error)

func (f rt) RoundTrip(r *http.Request) (*http.Response, error) { return f(r) }

type badReader struct{}

func (badReader) Read([]byte) (int, error) { return 0, errors.New("boom") }

func client(f rt) *http.Client { return &http.Client{Transport: f} }

func TestSuccess(t *testing.T) {
	h := &Handler{Client: client(func(r *http.Request) (*http.Response, error) {
		if r.URL.String() != Address {
			t.Fatal(r.URL)
		}
		return &http.Response{StatusCode: 200, Body: io.NopCloser(strings.NewReader("1.2.3.4\r\n"))}, nil
	})}
	r := h.HandleRequest(Request{})
	if r.StatusCode != 200 || !strings.Contains(r.Body, `"location": "1.2.3.4"`) {
		t.Fatalf("%+v", r)
	}
	if r.Headers["X-Custom-Header"] != "application/json" {
		t.Fatal("header")
	}
}

func TestRequestError(t *testing.T) {
	h := &Handler{Client: client(func(*http.Request) (*http.Response, error) {
		return nil, errors.New("down")
	})}
	r := h.HandleRequest(Request{})
	if r.StatusCode != 500 || r.Body != "{}" {
		t.Fatalf("%+v", r)
	}
}

func TestReadError(t *testing.T) {
	h := &Handler{Client: client(func(*http.Request) (*http.Response, error) {
		return &http.Response{StatusCode: 200, Body: io.NopCloser(badReader{})}, nil
	})}
	if r := h.HandleRequest(Request{}); r.StatusCode != 500 {
		t.Fatalf("%+v", r)
	}
}

func TestNewHandler(t *testing.T) {
	if NewHandler().Client != http.DefaultClient {
		t.Fatal("client")
	}
}
