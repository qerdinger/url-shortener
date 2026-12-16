// Package models holds the request models of the register service.
package models

import (
	"encoding/json"
	"errors"
	"net/url"
)

// ErrInvalidURL is returned when the url cannot be parsed to an absolute URL.
var ErrInvalidURL = errors.New("Cannot be parsed to URL")

// UrlCreation is the body of a register request.
type UrlCreation struct {
	url *url.URL
}

// SetUrl parses and stores the given URL; it must be absolute.
func (u *UrlCreation) SetUrl(raw string) error {
	parsed, err := url.ParseRequestURI(raw)
	if err != nil || parsed.Scheme == "" {
		return ErrInvalidURL
	}
	u.url = parsed
	return nil
}

// GetUrl returns the URL as string, or an error if it was never set.
func (u *UrlCreation) GetUrl() (string, error) {
	if u.url == nil {
		return "", errors.New("url is not set")
	}
	return u.url.String(), nil
}

// GetUrlAsURL returns the parsed URL (nil if unset).
func (u *UrlCreation) GetUrlAsURL() *url.URL { return u.url }

// UnmarshalJSON implements json.Unmarshaler.
func (u *UrlCreation) UnmarshalJSON(data []byte) error {
	var raw struct {
		Url *string `json:"url"`
	}
	if err := json.Unmarshal(data, &raw); err != nil {
		return err
	}
	if raw.Url == nil {
		return nil
	}
	return u.SetUrl(*raw.Url)
}

// String implements fmt.Stringer.
func (u *UrlCreation) String() string {
	if u.url == nil {
		return "UrlCreation{url='<nil>'}"
	}
	return "UrlCreation{url='" + u.url.String() + "'}"
}
