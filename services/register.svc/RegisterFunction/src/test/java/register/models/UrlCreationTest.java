package register.models;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;
import static org.junit.Assert.fail;

import org.junit.Test;

public class UrlCreationTest {

  @Test
  public void setUrlParsesValidUrl() throws Exception {
    UrlCreation u = new UrlCreation();
    u.setUrl("https://example.com/a?b=1");
    assertEquals("https://example.com/a?b=1", u.getUrl());
    assertEquals("example.com", u.getUrlAsURL().getHost());
  }

  @Test
  public void setUrlRejectsSyntaxError() {
    try {
      new UrlCreation().setUrl("not a url");
      fail("expected exception");
    } catch (Exception e) {
      assertEquals("Cannot be parsed to URL", e.getMessage());
    }
  }

  @Test
  public void setUrlRejectsUnknownScheme() {
    try {
      new UrlCreation().setUrl("foo://example.com");
      fail("expected exception");
    } catch (Exception e) {
      assertEquals("Cannot be parsed to URL", e.getMessage());
    }
  }

  @Test
  public void toStringContainsUrl() throws Exception {
    UrlCreation u = new UrlCreation();
    u.setUrl("http://example.com");
    assertTrue(u.toString().contains("http://example.com"));
  }
}
