package register.models;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;
import static org.junit.Assert.fail;

import org.junit.Test;

public class UrlCreationTest {

  @Test
  public void setUrlAcceptsValidUrl() throws Exception {
    UrlCreation u = new UrlCreation();
    u.setUrl("http://example.com/path");
    assertEquals("http://example.com/path", u.getUrl());
    assertEquals("example.com", u.getUrlAsURL().getHost());
    assertTrue(u.toString().contains("http://example.com/path"));
  }

  @Test
  public void setUrlRejectsInvalidSyntax() {
    try {
      new UrlCreation().setUrl("not a url");
      fail("expected exception");
    } catch (Exception e) {
      assertEquals("Cannot be parsed to URL", e.getMessage());
    }
  }

  @Test
  public void setUrlRejectsRelativeUri() {
    try {
      new UrlCreation().setUrl("/relative/only");
      fail("expected exception");
    } catch (Exception e) {
      assertEquals("Cannot be parsed to URL", e.getMessage());
    }
  }
}
