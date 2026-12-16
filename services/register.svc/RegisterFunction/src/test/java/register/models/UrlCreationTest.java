package register.models;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;
import static org.junit.Assert.fail;

import org.junit.Test;

public class UrlCreationTest {

  @Test
  public void setUrlParsesValidUrl() throws Exception {
    UrlCreation creation = new UrlCreation();
    creation.setUrl("https://example.com/a");
    assertEquals("https://example.com/a", creation.getUrl());
    assertEquals("example.com", creation.getUrlAsURL().getHost());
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
  public void setUrlRejectsMissingScheme() {
    try {
      new UrlCreation().setUrl("example.com/a");
      fail("expected exception");
    } catch (Exception e) {
      assertEquals("Cannot be parsed to URL", e.getMessage());
    }
  }

  @Test
  public void toStringContainsUrl() throws Exception {
    UrlCreation creation = new UrlCreation();
    creation.setUrl("https://example.com");
    assertTrue(creation.toString().contains("https://example.com"));
  }
}
