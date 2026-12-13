@api
Feature: Files
  In order to share files with my team
  As a space member
  I need files attached to space content, visible to members only

  Background:
    Given users:
      | name       | mail                   |
      | oa_sharer  | oa_sharer@example.com  |
      | oa_outside | oa_outside@example.com |
    And spaces:
      | title      | visibility |
      | File Space | private    |
    And "oa_sharer" is a member of the space "File Space"
    And content in spaces:
      | type         | title        | space      | author    | body           |
      | oa_wiki_page | Shared notes | File Space | oa_sharer | See attachment |
    And the file "oa-test.txt" is attached to "Shared notes"

  Scenario: A document page that is just one file opens the file
    Given I am logged in as "oa_sharer"
    When I visit the node "Shared notes"
    Then the response status code should be 200
    And the response should contain "Open Atrium acceptance test attachment."

  Scenario: A document page lists its attachments
    Given the file "oa-test-2.txt" is attached to "Shared notes"
    And I am logged in as "oa_sharer"
    When I visit the node "Shared notes"
    Then I should see "oa-test.txt"
    And I should see "oa-test-2.txt"
    When I visit the attachment "oa-test-2.txt"
    Then the response status code should be 200
    And the response should contain "Second attachment."

  Scenario: A non-member cannot download a private space's file
    Given I am logged in as "oa_outside"
    When I visit the attachment "oa-test.txt"
    Then the response status code should be 403
